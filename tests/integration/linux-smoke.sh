#!/bin/bash
# Opt-in: test a clean Linux installation of Steam app 222840 on loopback.
set -euo pipefail
if (( $# != 2 )); then
    echo "Usage: bash tests/integration/linux-smoke.sh SERVER_DIR STEAMCMD_DIR" >&2
    exit 2
fi
server=$(realpath "$1")
steamcmd=$(realpath "$2")
test -f "$steamcmd/linux32/steamclient.so"
cd "$(dirname "$0")/../.."
root=$PWD
bash eng/build-linux.sh
cd "$server"
sha256sum -c "$root/server/valve.sha256"
mkdir -p left4dead/addons
mod=$(mktemp --suffix=.so left4dead/addons/c6probeXXXXXXXX)
trap 'rm -f "$mod"' EXIT
cp "$root/build/campaign6_server.so" "$mod"
chmod 700 "$mod"
profile="$root/server/campaign6.cfg"
cfg=$(mktemp --suffix=.cfg left4dead/cfg/c6probeXXXXXXXX)
trap 'rm -f "$mod" "$cfg"' EXIT
cat "$profile" >"$cfg"
# Query effective settings on both maps without modifying server.cfg.
awk 'NF && $1 != "//" {keys=keys $1 ";"} END {print "alias c6_check \"" keys "\""}' "$profile" >>"$cfg"
# Simulate a late server.cfg requiring a lobby and advertising four places.
echo 'alias c6_reset "sv_visiblemaxplayers 4;sv_allow_lobby_connect_only 1;sv_visiblemaxplayers"' >>"$cfg"
echo 'alias c6_paused "sv_visiblemaxplayers;sv_allow_lobby_connect_only;sv_allow_lobby_connect_only 1;sv_allow_lobby_connect_only"' >>"$cfg"
# Keep Steam's per-run cache on the native Linux filesystem, not a WSL mount.
home=$(mktemp -d /tmp/campaign6-test.XXXXXXXX)
trap 'rm -f "$mod" "$cfg"; rm -rf -- "$home"' EXIT
export HOME=$home
mkdir -p "$HOME/.steam/sdk32"
ln -sfn "$steamcmd/linux32/steamclient.so" "$HOME/.steam/sdk32/steamclient.so"
ulimit -c 0
for seats in 3 5 6; do
    log="$root/build/linux/smoke-$seats.log"
    echo "Testing $seats players: $log"
    LD_LIBRARY_PATH="$PWD/bin:$PWD" timeout 45 ./srcds_linux -game left4dead -console \
        -insecure -nomaster -campaign6 -ip 127.0.0.1 -port 27182 -c6players "$seats" \
        +sv_lan 1 +exec "${cfg##*/}" +mp_gamemode coop +plugin_load "${mod%.so}" \
        +map l4d_hospital02_subway +wait 36 +c6_reset +status +c6_check \
        +changelevel l4d_hospital05_rooftop +wait 36 +c6_reset +status +c6_check \
        +plugin_pause 0 +c6_paused +quit </dev/null >"$log" 2>&1
    while read -r key value; do
        [[ -z "$key" || "$key" == // || "$key" == sv_allow_lobby_connect_only ]] && continue
        if [[ $(grep -Fc "\"$key\" = \"$value\"" "$log") -lt 2 ]]; then
            echo "Missing profile setting: $key $value" >&2
            exit 1
        fi
    done <"$profile"
    grep -q '^map *: l4d_hospital02_subway' "$log"
    # Clamped values can print as floats. Pausing must restore the original
    # values and allow the host to require a lobby again.
    test "$(grep -Ec "^\"sv_visiblemaxplayers\" = \"$seats(\\.0+)?\"" "$log")" = 2
    test "$(grep -Ec '^"sv_allow_lobby_connect_only" = "0(\.0+)?" .*min\. 0\.0+ max\. 0\.0+' "$log")" = 2
    grep -Eq '^"sv_visiblemaxplayers" = "-1"[[:space:]]*$' "$log"
    grep -Eq '^"sv_allow_lobby_connect_only" = "0(\.0+)?" \( def\. "1" \)[[:space:]]*$' "$log"
    grep -Eq '^"sv_allow_lobby_connect_only" = "1"[[:space:]]*$' "$log"
    grep -q '^map *: l4d_hospital05_rooftop' "$log"
    test "$(grep -c '^os *: Linux Dedicated' "$log")" = 2
    test "$(grep -c "^players .*($seats max).*unreserved" "$log")" = 2
    test "$(grep -c "^\[Campaign6\] coop: humans=$seats gameSlots=$seats .*survivor_limit=$seats visible=$seats lobbyOnly=0" "$log")" = 2
    echo "Passed: $seats slots on both maps and clean exit."
done
