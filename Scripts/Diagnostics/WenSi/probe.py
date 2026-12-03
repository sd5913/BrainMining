import json
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[2]))
from wensi_mcp import rpc

print(json.dumps(rpc("tools/call", {"name": "list_toolsets", "arguments": {}}), ensure_ascii=False))
