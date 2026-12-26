"""Align VCMI defaults with the AI libraries shipped in the U1 runtime."""
import json
import re
from pathlib import Path


def configure(stage: Path):
    settings = json.loads((stage / "defaults/settings.json").read_text())
    for key in ("adventureAlliedAI", "adventureEnemyAI"):
        if settings["ai"].get(key) != "Nullkiller":
            raise ValueError(f"Incorrect U1 default for {key}")
    for name in ("Nullkiller", "BattleAI"):
        module = stage / f"engine/AI/lib{name}.so"
        if not module.is_file() or module.stat().st_size == 0:
            raise FileNotFoundError(module)
    # Older profiles may lack the AI section. Keep explicit user settings intact.
    schema = stage / "engine/config/schemas/settings.json"
    text = schema.read_text()
    for key in ("adventureAlliedAI", "adventureEnemyAI"):
        pattern = rf'("{key}"\s*:\s*\{{[^{{}}]*?"default"\s*:\s*")Nullkiller2?(")'
        text, count = re.subn(pattern, r'\g<1>Nullkiller\2', text)
        if count != 1:
            raise ValueError(f"Unexpected VCMI schema for {key}")
    schema.write_text(text)
