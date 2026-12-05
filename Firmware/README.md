# Firmware Documentation

## 1. Overview

This directory contains the embedded firmware for the **STM32H750 Digital Function Generator**.

The firmware is developed in **C** using STM32 HAL and STM32CubeIDE. It controls the generation of the desired digital waveforms and their output.

The firmware supports four waveform types:
- Sine wave
- Square wave
- Triangle wave
- Decaying exponential

The system uses timer-triggered DAC conversions, DMA transfers, and ADC-based frequency control to generate continuous waveforms.

## 2. Firmware Features

- Generation of sine, square, triangle, and decaying exponential waveforms. And can be modified to produce arbitrary waveform.
- Direct Digital Synthesis (DDS) using a 32-bit phase accumulator.
- Lookup table (LUT) containing 8192 samples (2<sup>13</sup>).
- Timer-triggered DAC output using TIM6.
- Circular DMA transfers for continuous waveform generation.
- ADC-based frequency adjustment.
- Multiple frequency ranges covering 10 Hz to 50 kHz.
- GPIO-based user input and control.

## 3. Software Architecture

The firmware is organized into application-specific modules and STM32-generated peripheral configuration files.

### Directory Structure

```text
FG/
├── App/
│   └── Application-specific source and header files
│
├── Core/
│   ├── Inc/
│   └── Src/
│
├── Drivers/
│   ├── CMSIS/
│   └── STM32H7xx_HAL_Driver/
│
├── FG.ioc
└── ...
```

### Main Software Components

| Component | Responsibility |
|---|---|
| waveforms | Generates the samples for the selected waveform, and store them in LUTs |
| DDS | Controls waveform phase and output frequency |
| frequency | Handles frequency adjustment and range selection |
| input | Reads buttons and user controls |
| main | The full firmawe application |


## 4. Waveform Generation

### 4.1 Direct Digital Synthesis (DDS)

The firmware uses Direct Digital Synthesis to control waveform generation.

A 32-bit phase accumulator determines the position within the waveform lookup table. The phase accumulator is incremented for each generated sample, and its upper 13-bits are used to obtain the corresponding LUT index.

The output frequency is determined by:

$$
f_{\text{out}} = \frac{M \cdot f_{DAC}}{2^n}
$$

Where:

Where:
- $f_{\text{out}}$ : Output signal frequency (Hz).
- $M$ : Phase increment (phase step).
- $f_{DAC}$ : DAC sampling frequency (Hz).
- $n$ : Phase accumulator resolution (number of bits).

### 4.2 Lookup Table

The firmware uses an **8192-sample lookup table** to represent waveform data.



## 5. DAC and DMA Operation

The DAC converts digital samples into an analog output signal.

To avoid manually sending each sample to the DAC, the firmware uses DMA in circular mode.

The general operation is:

1. TIM6 generates the DAC trigger.
2. The DAC requests the next sample.
3. DMA transfers samples from memory to the DAC data register.
4. The callbacks update the corresponding half DMA buffer.
5. The DMA buffer is divided into two halfs, to use one half for transferring samples while the other half is being refreshed. 
6. The process repeats continuously.


**DMA buffer size:** 512 samples.

This approach reduces CPU involvement in sample-by-sample waveform output.

## 6. ADC-Based Frequency Control

ADC1 is used to read the analog frequency-control input.

The ADC operates with 12-bit resolution, producing values from 0 to 4095.

The measured value is used by the firmware to adjust the output frequency.

The supported frequency ranges are:

| Range | Frequency |
|---|---:|
| Range 1 | 10 Hz – 100 Hz |
| Range 2 | 100 Hz – 1 kHz |
| Range 3 | 1 kHz – 10 kHz |
| Range 4 | 10 kHz – 50 kHz |

The firmware adjusts the frequency according to the selected range.

## 7. STM32 Peripheral Configuration

| Peripheral | Function |
|---|---|
| DAC | Analog waveform output |
| DMA | Transfers waveform samples to the DAC |
| TIM6 | Triggers the DAC  |
| ADC1 | Reads the analog input frequency and converts it into a digital value |
| GPIO | Handles buttons and digital control signals |

*Add other peripherals here if they are used by your final firmware.*

## 8. Development Environment

| Item | Configuration |
|---|---|
| Microcontroller | STM32H750VBT6 |
| Programming Language | C |
| IDE | STM32CubeIDE |
| Configuration Tool | STM32CubeMX |
| Firmware Library | STM32 HAL |
| Processor Architecture | ARM Cortex-M7 |

## 9. Building and Flashing the Firmware

To build and flash the project:

1. Open STM32CubeIDE.
2. Select **File → Import → Existing Projects into Workspace**.
3. Select the firmware project directory.
4. Build the project using **Project → Build Project**.
5. Connect the STM32H750 development board.
6. Configure the appropriate ST-LINK connection.
7. Flash the firmware using **Run** or **Debug**.

The project includes its CubeIDE configuration and STM32 peripheral configuration files.

## 10. Additional Documentation

For more details about the hardware design, circuit implementation, signal generation theory, and experimental results, refer to:

**[Technical Report](../Documentation/Technical_Report.pdf)**

