from scipy import signal
import numpy as np
import json
from pathlib import Path

current_dir = Path(__file__).parent

fs = 48000  # sampling frequency
n_samples = 32

# create a biquad lowpass butterworth filter
b, a = signal.butter(2, 1000, btype="low", fs=fs)

# create a test input signal (two sine waves at 500 Hz and 2000 Hz)
input_signal = 0.5 * np.sin(2 * np.pi * 500 * np.arange(n_samples) / fs) + 0.5 * np.sin(
    2 * np.pi * 2000 * np.arange(n_samples) / fs
)

# apply the filter to the input signal twice in a block processing manner with state preservation
zi = np.zeros(max(len(a), len(b)) - 1)  # initial conditions for the filter
output_signal_1, zi = signal.lfilter(b, a, input_signal, zi=zi)  # first pass
output_signal_2, zi = signal.lfilter(b, a, input_signal, zi=zi)  # second pass with preserved state

# get the frequency response of the filter at 5 frequencies
frequencies = [100, 500, 1000, 2000, 5000]
w, h = signal.freqz(b, a, worN=frequencies, fs=fs)

data = {
    "b": b.tolist(),
    "a": a.tolist(),
    "input_signal": input_signal.tolist(),
    "output_signal_1": output_signal_1.tolist(),
    "output_signal_2": output_signal_2.tolist(),
    "frequencies": frequencies,
    "frequency_response_mag": np.abs(h).tolist(),
    "frequency_response_phase": np.angle(h).tolist(),
}

with open(current_dir / "biquad_reference.json", "w") as f:
    json.dump(data, f, indent=2)
