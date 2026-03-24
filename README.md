# Auto-Wah VST3 Audio Plugin

A real-time Auto-Wah digital audio effect built with **C++** and the **JUCE framework**. This plugin emulates the classic Wah-Wah pedal behavior by utilizing a time-varying Infinite Impulse Response (IIR) Band-Pass filter, modulated by a custom Low-Frequency Oscillator (LFO). 

Designed for low-latency studio use, the project demonstrates a complete DSP development pipeline: from mathematical modeling and MATLAB prototyping to a thread-safe, CPU-optimized VST3 implementation.

## Key Features

* **Dynamic LFO Modulation:** Automatically sweeps the filter's center frequency ($f_c$) between 400Hz and 2200Hz to create the signature "vocal" Wah effect.
* **True Stereo Processing:** Independent filter states ($w_1, w_2$) for the Left and Right channels ensure phase coherence and prevent cross-channel bleeding.
* **Thread-Safe Architecture:** Utilizes JUCE's `AudioParameterFloat` for atomic, lock-free communication between the high-priority audio processing thread and the GUI message thread.
* **CPU Optimized:** Implements `juce::ScopedNoDenormals` to prevent CPU spikes caused by subnormal numbers in the IIR feedback loop, and strictly avoids dynamic memory allocation during the `processBlock` execution.
* **DAW Automation Ready:** Fully exposed "Smart Parameters" (Speed, Mix, Q) that can be seamlessly mapped and automated within any major VST3-compatible host.

## DSP Architecture

The core of the plugin relies on a 2nd-order (Biquad) IIR Band-Pass filter. 

1.  **Algorithm Structure:** Implemented using the **Direct Form II Transposed** (Canonical) structure, which requires only two memory delay lines and minimizes quantization noise.
2.  **Coefficient Calculation:** Filter coefficients are recalculated per-sample based on the **RBJ Audio EQ Cookbook** formulas, derived via the Bilinear Transform with frequency pre-warping.
3.  **Prototyping:** The algorithm was initially modeled, validated, and spectrally analyzed in **MATLAB** to guarantee stability across the entire modulation sweep before writing the C++ DSP core.

## Technologies Used

* **C++ (C++17/20)**
* **JUCE Framework** (v7.x)
* **MATLAB** (for DSP prototyping and ground-truth validation)
* **Digital Audio Workstations (DAWs)** (for VST3 testing: e.g., Reaper, Ableton Live)

## Parameters

| Parameter | Range | Default | Description |
| :--- | :--- | :--- | :--- |
| **Speed (LFO)** | 0.1 Hz - 10.0 Hz | 3.0 Hz | Controls the rate at which the filter sweeps across the frequency spectrum. |
| **Q (Resonance)**| 0.1 - 10.0 | 2.5 | Determines the bandwidth of the filter. Higher values create a sharper, more pronounced vocal peak. |
| **Mix (Dry/Wet)**| 0.0 - 1.0 (0-100%)| 0.9 | Blends the uncompressed, original signal with the filtered signal. |
