import json
import numpy as np
from scipy.interpolate import PchipInterpolator
from pathlib import Path

current_dir = Path(__file__).parent

x = np.array([0.0, 1.0, 2.0, 3.0, 6.0])
y = np.array([0.0, 1.0, 1.0, 10.0, 0.0])
xq = np.array([-1.0, 0.5, 1.5, 5.0, 6.5])

pchip = PchipInterpolator(x, y, extrapolate=True)
linear = np.interp(xq, x, y)

pchip_values = pchip(xq)

# constant extrapolation for out-of-bounds values
pchip_values = np.where(xq < x[0], y[0], pchip_values)
pchip_values = np.where(xq > x[-1], y[-1], pchip_values)

data = {
    "x": x.tolist(),
    "y": y.tolist(),
    "x_query": xq.tolist(),
    "pchip": {"y": pchip_values.tolist()},
    "linear": {"y": linear.tolist()},
}

with open(current_dir / "pchip_reference.json", "w") as f:
    json.dump(data, f, indent=2)
