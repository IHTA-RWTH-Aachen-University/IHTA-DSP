import json
import numpy as np
from scipy.interpolate import PchipInterpolator, CubicHermiteSpline
from pathlib import Path

current_dir = Path(__file__).parent

x = np.array([0.0, 1.0, 2.0, 3.0, 6.0])
y = np.array([0.0, 1.0, 1.0, 10.0, 0.0])
xq = np.array([-1.0, 0.5, 1.5, 2.9, 5.0, 6.5])

pchip = PchipInterpolator(x, y, extrapolate=True)
linear = np.interp(xq, x, y)

tension = 0.5
cardinal_derivatives = np.zeros_like(y)
cardinal_derivatives[0] = (1 - tension) * (y[1] - y[0]) / (x[1] - x[0])
cardinal_derivatives[-1] = (1 - tension) * (y[-1] - y[-2]) / (x[-1] - x[-2])
cardinal_derivatives[1:-1] = (1 - tension) * (y[2:] - y[:-2]) / (x[2:] - x[:-2])
cardinal = CubicHermiteSpline(x, y, cardinal_derivatives, extrapolate=True)

catmull_rom_derivatives = np.zeros_like(y)
catmull_rom_derivatives[0] = (y[1] - y[0]) / (x[1] - x[0])
catmull_rom_derivatives[-1] = (y[-1] - y[-2]) / (x[-1] - x[-2])
catmull_rom_derivatives[1:-1] = (y[2:] - y[:-2]) / (x[2:] - x[:-2])
catmull_rom = CubicHermiteSpline(x, y, catmull_rom_derivatives, extrapolate=True)

pchip_values = pchip(xq)
cardinal_values = cardinal(xq)
catmull_rom_values = catmull_rom(xq)

# constant extrapolation for out-of-bounds values
pchip_values = np.where(xq < x[0], y[0], pchip_values)
pchip_values = np.where(xq > x[-1], y[-1], pchip_values)
cardinal_values = np.where(xq < x[0], y[0], cardinal_values)
cardinal_values = np.where(xq > x[-1], y[-1], cardinal_values)
catmull_rom_values = np.where(xq < x[0], y[0], catmull_rom_values)
catmull_rom_values = np.where(xq > x[-1], y[-1], catmull_rom_values)

data = {
    "x": x.tolist(),
    "y": y.tolist(),
    "x_query": xq.tolist(),
    "pchip": {"y": pchip_values.tolist()},
    "linear": {"y": linear.tolist()},
    "cardinal": {"y": cardinal_values.tolist()},
    "catmull_rom": {"y": catmull_rom_values.tolist()}
}

with open(current_dir / "pchip_reference.json", "w") as f:
    json.dump(data, f, indent=2)
