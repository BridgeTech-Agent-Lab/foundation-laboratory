#!/usr/bin/env python3
"""Create a deterministic stereo WAV for Laboratory USB-input tests."""

import argparse
import math
import wave


def main() -> None:
    parser = argparse.ArgumentParser()
    parser.add_argument("output")
    args = parser.parse_args()

    rate = 44100
    frames = rate // 2
    with wave.open(args.output, "wb") as stream:
        stream.setnchannels(2)
        stream.setsampwidth(2)
        stream.setframerate(rate)
        for index in range(frames):
            phase = 2.0 * math.pi * 440.0 * index / rate
            left = int(12000.0 * math.sin(phase))
            right = int(6000.0 * math.sin(phase * 2.0))
            stream.writeframesraw(left.to_bytes(2, "little", signed=True))
            stream.writeframesraw(right.to_bytes(2, "little", signed=True))


if __name__ == "__main__":
    main()
