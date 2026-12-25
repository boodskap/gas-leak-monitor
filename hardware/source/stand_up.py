"""Stands the model up as it hangs on the wall: its back at y = 0, its top toward +z. For the cutaway."""
import json, sys

model = json.load(open(sys.argv[1]))
for b in model["bodies"]:
    m = b["matrix"]  # columns one after the other
    b["matrix"] = [v for c in range(4) for v in (m[4 * c], -m[4 * c + 2], m[4 * c + 1], m[4 * c + 3])]
json.dump(model, open(sys.argv[2], "w"))
