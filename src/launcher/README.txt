CAMPAIGN6  |  Left 4 Dead 1 for Windows
=======================================

Extract the entire ZIP. Keep Campaign6.exe and the plugin folder together.
You need the original Left 4 Dead installed in Steam. No compiler, Python,
PowerShell script or dedicated server is needed to play.

JOIN
1. Sign in to Steam and close Left 4 Dead.
2. Open Campaign6.exe. If needed, browse to Steam's left4dead.exe.
3. Paste the host's full invite and select Join campaign.
   If the game shows a pre-filled password, click OK.

You can also leave the field blank to open the game console. Enter the
host's commands there. Only use trusted invites and disposable game codes.
A code supplied to the launcher is passed on the game process command line.

HOST ON LAN
Select Host on LAN and pick the campaign and team size. Check that the
address is on the same network as your friends, then Host campaign.
The launcher copies your LAN invite when the game starts. Send it to
your friends. They can join when the map has loaded.
LAN games have no password. Use only on a trusted network.

HOST VIA INTERNET
1. Select Host via Internet and pick a campaign and team size. You count
   as one of the five or six survivors.
2. Type the public IPv4 address that your friends can reach. You can
   include an external port, for example 192.0.2.10:27100.
3. Select Host with password. The launcher copies the invite when the
   game starts. Send the whole line privately. It includes a new
   password for this game. Friends can join when the map has loaded.

To copy an invite again or to change the address, open the launcher
from the taskbar and select Copy invite. This keeps the same password.

Friends must be able to reach your PC on UDP 27015. The address changes
the invite only. The launcher does not change router or firewall
settings. Exiting the game ends the session for everyone.

EXIT
Quit the game normally. The launcher removes its temporary plugin from
left4dead\addons when the game exits. Closing the launcher during play
minimizes it instead. If interrupted, launch the same version and exit
normally to clean up. Delete the extracted folder to remove the launcher.

Custom sessions run with -insecure (VAC off). Exit the game completely
and launch from Steam to return to regular matchmaking. No Steam launch
options or antivirus settings need to be changed.

Source, checksums, supported game builds and hosting guides:
https://github.com/krivokhatko/left4dead-campaign6
