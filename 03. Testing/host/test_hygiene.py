from pathlib import Path
import sys
import tempfile
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[2] / "tools"))
import project
import security_audit

ROOT = Path(__file__).resolve().parents[2]

ALLOWED_ROOT_FILES = {
    ".editorconfig",
    ".gitattributes",
    ".gitignore",
    "AGENTS.md",
    "CHANGELOG.md",
    "CLAUDE.md",
    "GEMINI.md",
    "LICENSE",
    "README.md",
    "SECURITY.md",
    "platformio.ini",
    "project-status.json",
    "quick-reference.html",
}

ALLOWED_ROOT_DIRS = {
    ".agents",
    ".git",
    ".githooks",
    ".github",
    ".pio",
    ".pytest_cache",
    ".tmp",
    ".venv",
    "00. Requirements",
    "01. Planning",
    "02. Implementation",
    "03. Testing",
    "04. Documentation",
    "05. Go-Live",
    "__pycache__",
    "companion",
    "tools",
    "venv",
}


class HygieneTests(unittest.TestCase):
    def test_repo_root_stays_tidy(self):
        unexpected = []
        for entry in ROOT.iterdir():
            if entry.is_dir():
                if entry.name not in ALLOWED_ROOT_DIRS:
                    unexpected.append(f"dir:{entry.name}")
            elif entry.name not in ALLOWED_ROOT_FILES:
                unexpected.append(f"file:{entry.name}")
        self.assertEqual(unexpected, [], f"Unexpected root entries: {unexpected}")

    def test_agents_and_github_skills_are_byte_identical(self):
        project.check_skills_parity(ROOT)

    def test_markdown_files_valid_utf8_without_nul_bytes(self):
        skip = {".git", ".pio", "node_modules", ".venv", "venv", ".tmp"}
        for md in ROOT.rglob("*.md"):
            if any(part in skip for part in md.parts):
                continue
            raw = md.read_bytes()
            self.assertNotIn(b"\x00", raw, f"NUL byte in {md}")
            raw.decode("utf-8")

    def test_security_audit_passes_on_repo(self):
        self.assertEqual(security_audit.scan_repo(ROOT), [])

    def test_security_audit_catches_paths_and_secret_files(self):
        with tempfile.TemporaryDirectory() as tmp:
            tmp_root = Path(tmp)
            # Construct synthetic strings dynamically so this test file stays audit-clean.
            bad_path = "C:" + "\\Users\\" + "realperson\\secrets.txt"
            (tmp_root / "notes.md").write_text(f"Path: {bad_path}\n", encoding="utf-8")
            (tmp_root / "watch_config.h").write_text("#define WIFI_PASS \"demo\"\n", encoding="utf-8")
            findings = security_audit.scan_repo(tmp_root)
            rules = {item["rule"] for item in findings}
            self.assertIn("hardcoded_windows_user_path", rules)
            self.assertIn("tracked_local_secret_file", rules)

    def test_doctor_report_is_healthy(self):
        report = project.doctor_report(ROOT)
        self.assertTrue(report["layout_ok"], report["layout_error"])
        self.assertEqual(report["security_audit_findings"], 0)
