"""Turn a CSV with columns side,price,qty into Flint's orders file.
Usage: python tools/convert.py data.csv 0.05 > data/real.txt   (0.05 = tick size)
The first price maps to 100. Rows outside 1..255 are skipped and counted."""
import csv, sys

base, skipped = None, 0
with open(sys.argv[1], newline="") as f:
    for i, row in enumerate(csv.DictReader(f), 1):
        row = {k.lower(): v for k, v in row.items()}
        price = float(row.get("price"))
        base = price if base is None else base
        p = 100 + round((price - base) / float(sys.argv[2]))
        if "isbuyermaker" in row:   # Binance trades: rest on the maker side
            row["side"] = "buy" if row["isbuyermaker"] == "True" else "sell"
            row["qty"] = min(100, -(-float(row["quantity"]) * 100 // 1))
        qty = int(float(row["qty"]))
        if not (1 <= p <= 255) or qty <= 0:
            skipped += 1
            continue
        side = "B" if row["side"].strip().lower().startswith("b") else "S"
        print("N", i, side, p, qty)
print("skipped", skipped, file=sys.stderr)
