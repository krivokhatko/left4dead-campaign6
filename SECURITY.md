# Security policy

Report security problems privately through [GitHub's vulnerability reporting form](https://github.com/krivokhatko/left4dead-campaign6/security/advisories/new) or email **krivokhatko@gmail.com**. Include the version, affected component, impact and a minimal reproduction that doesn't involve other players or real credentials. Please don't publish unresolved security issues in the public tracker.

The current release and `main` are maintained. Game compatibility is specific to the [listed Steam builds](docs/testing.md#supported-game-builds).

- Use the official release or review and build the plugin yourself. Never disable antivirus, weaken Steam verification or skip the version checks to make it load.
- The launcher accepts only IPv4 invites and disposable Campaign6 codes. The code is passed to the game in its command line. Never use a personal password.
- These are private, direct-connect games with VAC disabled. Play only with people you trust. A password is not a firewall.
- Remove invitation codes, player names, Steam IDs and IP addresses from reports. Never attach dumps, credentials, raw console logs or private server settings.
- For a leaked Internet invite, exit the host game and launch again for a fresh code.

## Verify a release

Download the ZIP or plugin and `SHA256SUMS` from the **same** [official release](https://github.com/krivokhatko/left4dead-campaign6/releases/latest).
Run `Get-FileHash .\Campaign6-Windows.zip -Algorithm SHA256` in PowerShell
and compare the result with the matching line in `SHA256SUMS`. Stop if they differ.

Both published ZIPs (from v1.1.0) and the three standalone plugins (from
v1.2.0) have GitHub build provenance. With a recent GitHub CLI, substitute
your filename and release tag in this example:

```powershell
gh attestation verify .\campaign6_server.so --repo krivokhatko/left4dead-campaign6 `
  --signer-workflow krivokhatko/left4dead-campaign6/.github/workflows/build.yml `
  --source-ref refs/tags/v1.5.0
```

This verifies the build origin. It is not a Windows Authenticode signature
or a guarantee of safety. The Windows files are not code-signed yet. See the
[code signing policy](docs/code-signing.md). If you prefer not to run unsigned
binaries, review and [build the source](docs/building.md).
