#!/usr/bin/env python3
"""TinyML Quantized Inference Runner.

Author: Suhaib Kashif (BSSE 23108)
"""

from __future__ import annotations

import json
from pathlib import Path
from typing import Dict, List

from tinyml.train_and_quantize import extract_features, sigmoid, train_and_quantize

MODEL_PATH = Path(__file__).resolve().parent / "model_int8.json"


def load_model() -> Dict:
    if not MODEL_PATH.exists():
        return train_and_quantize()
    return json.loads(MODEL_PATH.read_text())


def score_window(currents_ma: List[float], voltages_v: List[float]) -> float:
    m = load_model()
    x = extract_features(currents_ma, voltages_v)
    fx = [abs(x[0] - 0.256), x[1], x[2], x[3]]
    deq_w = [qw * m["scale"] for qw in m["weights_int8"]]
    return round(sigmoid(sum(wi * xi for wi, xi in zip(deq_w, fx)) + m["bias"]), 4)


if __name__ == "__main__":
    normal_score = score_window([210.0] * 16, [12.0] * 16)
    stall_score = score_window([15.0] * 16, [12.1] * 16)
    high_score = score_window([720.0] * 16, [11.6] * 16)
    print(f"[TinyML] Inference scores -> normal={normal_score}, stall={stall_score}, high={high_score}")
