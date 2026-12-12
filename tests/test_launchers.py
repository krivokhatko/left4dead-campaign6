"""Offline checks of the launchers and their shared server settings."""
from pathlib import Path
import unittest

ROOT = Path(__file__).resolve().parents[1]


class LauncherTests(unittest.TestCase):
    def test_powershell_launchers_start_on_a_default_windows_install(self):
        launchers = [path for path in ROOT.glob("*.cmd")
                     if "powershell.exe" in path.read_text(encoding="ascii")]
        self.assertTrue(launchers)
        for path in launchers:
            with self.subTest(launcher=path.name):
                lines = path.read_text(encoding="ascii").splitlines()
                start, = (i for i, line in enumerate(lines) if "powershell.exe" in line)
                # Windows blocks unsigned scripts by default, and scripts from a downloaded ZIP.
                self.assertIn(' -NoProfile -ExecutionPolicy Bypass -File "%~dp0', lines[start])
                # With the module path of PowerShell 7, Windows PowerShell 5.1 finds no Get-FileHash.
                self.assertIn('set "PSModulePath="', lines[:start])

    def test_shared_profile_only_contains_host_settings(self):
        # No credentials, transport overrides, client preferences or per-map
        # difficulty resets in the file shared with the Windows launchers.
        lines = (ROOT / "server/campaign6.cfg").read_text(encoding="ascii").splitlines()
        settings = {}
        for line in lines:
            if not line or line.startswith("//"):
                continue
            key, value = line.split(" ")
            self.assertNotIn(key, settings)
            settings[key] = value
        self.assertEqual(settings, {
            "sv_gametypes": "coop", "sv_allow_lobby_connect_only": "0",
            "sv_cheats": "0", "sv_consistency": "1", "motd_enabled": "0", "sv_alltalk": "1",
            "sv_minrate": "20000", "sv_maxrate": "0", "sv_mincmdrate": "30",
            "net_splitpacket_maxrate": "30000",
        })


if __name__ == "__main__":
    unittest.main()
