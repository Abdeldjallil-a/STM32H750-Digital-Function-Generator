# STM32H750 Digital Function Generator
A microcontroller-based digital function generator built around the STM32H750VBT6, developed as my Bachelor's degree final-year project.

## Overview

The aim of this project was to design and implement a digital function generator capable of producing various standard waveforms with adjustable frequency, amplitude, and DC offset. The system was developed around the STM32H750VBT6 microcontroller, taking advantage of its built-in features and incorporating an external signal conditioning circuit.


## Features
- **Four waveform types:**
  - Sine wave
  - Square wave
  - Triangle wave
  - Decaying exponential

- **Frequency range:** 10 Hz to 50 kHz.
- **Direct Digital Synthesis (DDS):** Uses a 32-bit phase accumulator.
- **Lookup Table:** Uses 8192 samples for waveform representation.
- **DAC output:** Uses the microcontroller's 12-bit DAC.
- **DMA transfers:** Circular DMA operation for continuous waveform generation.
- **Timer triggering:** Uses TIM6 to control DAC conversion timing.
- **Frequency adjustment:** ADC-based frequency control with multiple frequency ranges.
- **User interface:** GPIO-based buttons and input controls.


## System Architecture
The project consists of multiple sections. Some related to the software part, 
which are the frequency control unit (Frequency Range Selector, Direct Digital 
Synthesis technique DDS) and waveform generating unit. The others are related 
to the hardware part, including the low pass filter, Amplitude control and DC 
offset unit.  

The following diagram illustrates the overall system architecture:



![System Architecture](Hardware/Schematics/system-architecture.png)
## Waveform Generation
Using programming techniques and mathematical calculations, the desired waveforms are generated as digital samples and stored in lookup tables (LUTs). The firmware then selects the requested waveform and controls its frequency before transferring the samples to the DAC for digital-to-analog conversion. Finally, the analog signal passes through a low-pass filter to reduce high-frequency noise and minimize the staircase effect.

LUTs They are essential to the design because they store waveform samples in advance, eliminating the need for real-time calculations. They also play a key role in implementing DMA-based waveform generation and the DDS technique.

The STM32H750VBT6 has 1MB of RAM, which provides the 
ability to generate multiple LUTs with a large number of samples. 

Instead of wasting CPU clock cycles transferring samples from memory to the 
DAC, the DMA technique is used. This allows the CPU to remain free for other 
tasks.

The staircase effect in digital function generators occurs when a continuous waveform, such as a sine or triangle wave, is represented by discrete voltage levels rather than a smooth signal. This effect is caused by the DAC converting digital samples into analog voltage steps.


## Firmware
The embedded firmware is developed in **C** using STM32CubeIDE and the STM32 Hardware Abstraction Layer (HAL) library.

It is responsible for:

- Initializing and configuring the required microcontroller peripherals.
- Generating waveform samples and storing them in lookup tables.
- Processing user inputs.
- Managing waveform selection and frequency adjustment.
- Implement the Direct Digital Synthesis (DDS) technique for precise frequency control. 
- Managing DMA transfers and DAC output.


For a detailed explanation of the firmware architecture, peripheral configuration, and implementation, see:

[**Firmware Documentation**](Firmware/README.md)

## DMA and DDS Operation
**DMA:** Instead of wasting CPU clock cycles transferring samples from memory to the DAC, the DMA technique is used. This allows the CPU to remain free for other tasks. 

**DDS**:
Direct Digital Synthesis (DDS) is a technique used to generate precise, tunable analog waveforms from a fixed-frequency reference clock. By calculating waveform data digitally, DDS systems provide exceptional frequency resolution, 
rapid switching speeds, and fine phase control for modern communications and 
test equipment. 


**Integration of DMA with DDS:** Since the DDS process is handled by the CPU while sample transfer is managed by DMA, both techniques must work together. This is achieved using the STM32 Hardware Abstraction Layer (HAL) library. When the DMA finishes transferring the first half of the buffer, it triggers an interrupt, allowing the CPU to refill that half while the DMA transfers the second half. Once the second half is transferred, another interrupt is triggered, and the CPU refills it with the next samples. This process repeats continuously, ensuring uninterrupted waveform generation. 

## Frequency Control
- The output frequency is controlled using a potentiometer-based knob, which provides an analog voltage to ADC1 through a voltage reference.

- The ADC reads the knob position with 12-bit resolution (0–4095).

- The frequency range is selected using dedicated push buttons.

- The four frequency ranges are:
    - 10–100 Hz
    - 100 Hz–1 kHz
    - 1–10 kHz
    - 10–50 kHz



- The selected frequency is used to update the DDS phase increment.

## Hardware

After the STM32 generates the desired waveform, it passes through a low-pass filter to remove high frequency components and reduce the staircase effect. The external circuit then adjusts the signal's amplitude and DC offset.

### Main Components

| Component | Purpose |
|---|---|
| STM32H750VBT6 | Main microcontroller |
| Internal 12-bit DAC | Digital-to-analog conversion |
| Internal 12-bit ADC1 | Reads the frequency-control input |
| TIM6 | Provides DAC conversion triggers |
| Analog output stage | Conditions and adapts the DAC signal | 
|Operational Amplifier (TL084, TL071) | Manipulate analog signal|
|Buck Converter (LM2596) |  Step down the voltage|
|Low-Dropout Regulator (AMS1117)| Used to obtain a steady voltage 3.3V from 5V|
|Voltage Converter (ICL7660) | Converts a positive voltage into a negative voltage|
|Metal Film Resistors|  Provide better temperature stability, lower noise, improved protection, and better waveform quality|
|Ceramic Capacitor | Used to filter high frequency noise|
|Electrolytic Capacitor |Handle slower and larger current changes|
|Power Supply | Provides the required voltage and current|
|Linear Potentiometer| Adjusts frequency, amplitude, and DC offset|
|Push Buttons | Selects the waveform and frequency range


### Analog Signal Conditioning

The external analog circuit processes the DAC output through several stages:

**Low-Pass Filter → Buffer → Bipolar Conversion → Amplitude Scaling → DC Offset Control → Output Buffer**

These stages condition the DAC signal and provide the required output characteristics.

### Power Supply

The project uses a power supply obtained from a receiver as its initial DC source. Additional voltage rails are derived using voltage conversion and regulation circuits to supply the microcontroller and analog stages.

### Complete Circuit Schematic

The following schematic provides an overview of the hardware design and the connections between its main components.

[![Complete Circuit Schematic](Hardware/Schematics/complete-circuit-schematic.png)](Hardware/Schematics/complete-circuit-schematic.png)

*Complete circuit schematic of the digital function generator.*

The analog circuits were simulated using **LTspice** during the design process.

For detailed explanations of the circuit stages, component selection, power supply, and simulation results, refer to the [Hardware Documentation](Hardware/README.md).


## Project Structure

```text
STM32H750-Digital-Function-Generator/
│
├── README.md
├── .gitignore
│
├── Documentation/
│   ├── README.md
│   ├── Technical_Report.pdf
│   └── Project_Poster.pdf
│
├── Firmware/
│   ├── README.md
│   └── FG/
│       ├── App/
│       │   ├── DDS.c
│       │   ├── DDS.h
│       │   ├── frequency.c
│       │   ├── frequency.h
│       │   ├── input.c
│       │   ├── input.h
│       │   ├── waveforms.c
│       │   └── waveforms.h
│       │
│       ├── Core/
│       │   ├── Inc/
│       │   ├── Src/
│       │   └── Startup/
│       │
│       ├── Drivers/
│       │   ├── CMSIS/
│       │   └── STM32H7xx_HAL_Driver/
│       │
│       ├── .settings/
│       ├── .cproject
│       ├── .mxproject
│       ├── .project
│       ├── FG.ioc
│       ├── STM32H750VBTX_FLASH.ld
│       └── STM32H750VBTX_RAM.ld
│
├── Hardware/
│   ├── README.md
│   ├── Components/
│   │   └── STM32H750_Function_Generator_BOM.xlsx
│   │
│   └── Schematics/
│       ├── README.md
│       ├── complete-circuit-schematic.png
│       └── system-architecture.png
│
└── Media/
    ├── README.md
    │
    ├── Photos/
    │   ├── breadboard-prototype.jpg
    │   ├── solderboard-prototype.jpg
    │   └── prototype-with-integrated-power-supply.jpg
    │
    ├── Oscilloscope-Captures/
    │   ├── waveform-generation.png
    │   ├── signal-parameter-adjustment.png
    │   └── low-pass-filter-effect.png
    │
    └── Video/
        └── function-generator-demo-thumbnail.jpg
```


## Getting Started

### Requirements

#### Software Requirements

- **STM32CubeIDE** – For importing, building, and debugging the firmware.
- **STM32CubeMX** – For configuring and managing STM32 peripherals through the `.ioc` project file.
- **STM32CubeProgrammer** – For programming the microcontroller (optional if flashing directly through STM32CubeIDE).
- **ST-LINK USB Driver** – Required for communication with the ST-LINK programmer/debugger.

#### Hardware Requirements

- **STM32H750VBT6** microcontroller.
- Compatible ST-LINK programmer/debugger.
- Frequency-control potentiometer.
- Push buttons for waveform and frequency-range selection.
- Analog output-conditioning circuit.
- Appropriate power supply for the digital and analog circuits.

> **Note:** The STM32H750VBT6 is used as the reference microcontroller. Other STM32 models can also be used, provided they have the required peripherals (DAC, ADC, Timer, and DMA). The following configurations may need to be adapted:
> - DAC, ADC, Timer, and DMA configuration.
> - Clock settings and sampling rates.
> - GPIO pin assignments.
> - Firmware initialization and peripheral settings.
> - DMA buffer memory configuration, if required.
> - DAC output scaling and analog circuit settings, if necessary.


#### Testing Equipment (Recommended)

- Oscilloscope – For observing and measuring the generated waveforms.
- Digital multimeter – For checking supply voltages and analog output levels.

### Build and Flash
Follow the steps below to set up the project and run the firmware on the STM32H750VBT6.

### 1. Clone the Repository

Clone the repository to your local machine:

```bash
git clone <repository-url>
```

Alternatively, download the repository as a ZIP file and extract it.

### 2. Import the Firmware Project

1. Open **STM32CubeIDE**.
2. Navigate to **File → Import**.
3. Select **General → Existing Projects into Workspace**.
4. Browse to the firmware project directory:

   `Firmware/FG/`

5. Select the detected project and click **Finish**.

### 3. Build the Project

1. Select the imported firmware project in the Project Explorer.
2. Make sure the appropriate build configuration is selected.
3. Navigate to **Project → Build Project**.
4. Wait for the compilation process to finish.
5. Check the Console and Problems views for any errors or warnings.

### 4. Flash the Firmware

1. Connect the STM32H750VBT6 board to your computer using an ST-LINK programmer/debugger.
2. Make sure the required power supply and hardware connections are properly configured.
3. Select the project in STM32CubeIDE.
4. Click **Run** or **Debug** to program the microcontroller.
5. Reset the board and verify that the system starts correctly.

### 5. Test the Function Generator

After programming the microcontroller:

1. Connect the function generator output to an oscilloscope.
2. Select the desired waveform using the push buttons.
3. Adjust the output frequency using the frequency-control knob.
4. Observe the generated waveform on the oscilloscope.
5. Test the available frequency ranges and waveform types.


## Demonstration

This section presents the hardware prototypes, oscilloscope measurements, and a video demonstration of the digital function generator.

### Project Photos

The following photos show the hardware implementation at different stages of the project.

![Breadboard Prototype](Media/Photos/breadboard-prototype.jpg)

*Initial function generator implementation using a breadboard.*

![Solderboard Prototype](Media/Photos/solderboard-prototype.jpg)

*Function generator implementation using a soldering board.*

![Prototype with Integrated Power Supply](Media/Photos/prototype-with-integrated-power-supply.jpg)

*Soldering board combined with the power supply inside the enclosure.*

### Oscilloscope Captures

The following oscilloscope captures illustrate the generated waveforms, output parameter adjustment, and the effect of the low-pass filter.

![Waveform Generation](Media/Oscilloscope-Captures/waveform-generation.png)

*The four generated waveforms: sine, square, triangle, and decaying exponential.*

![Signal Parameter Adjustment](Media/Oscilloscope-Captures/signal-parameter-adjustment.png)

*Adjustment of the output frequency, amplitude, and DC offset.*

![Low-Pass Filter Effect](Media/Oscilloscope-Captures/low-pass-filter-effect.png)

*Comparison between the DAC output signal, which exhibits a staircase effect, and the signal after low-pass filtering.*

### Video Demonstration

Watch the video below for a demonstration of the digital function generator, including its hardware implementation and main operating features.

[![Function Generator Demonstration](Media/Video/function-generator-demo-thumbnail.jpg)](https://youtu.be/Wpt7gwBAvc8)

[Watch the full demonstration on YouTube](https://youtu.be/Wpt7gwBAvc8)



## Documentation

The following documents provide additional information about the project, its design, implementation, and results.

| Document | Description |
|---|---|
| [Technical Report](Documentation/Technical_Report.pdf) | Detailed documentation covering the project design, theoretical background, hardware implementation, firmware development, and experimental results. |
| [Project Poster](Documentation/Project_Poster.pdf) | Visual overview of the project, highlighting its main objectives, architecture, implementation, and results. |
| [Firmware Documentation](Firmware/README.md) | Detailed explanation of the firmware architecture, waveform generation, peripheral configuration, and DMA/DAC operation. |
| [Hardware Documentation](Hardware/README.md) | Detailed explanation of the hardware architecture, circuit stages, component selection, power supply, and LTspice simulations. |

## Results

The project successfully reached the firmware implementation and prototype testing stages. The function generator was implemented and tested using a breadboard-based setup, allowing us to verify the main waveform generation functions.

However, the complete hardware assembly and final integration were not finished before the project presentation due to time constraints.

During testing, some signal distortion was observed at higher frequencies. We suspect that this may be related to the breadboard setup, particularly its wiring and parasitic effects, although the exact cause was not conclusively identified. Further testing using a properly assembled PCB and improved circuit connections would be necessary to investigate and address this issue.

Despite these limitations, the project allowed us to implement and explore several important embedded systems concepts, including Direct Digital Synthesis (DDS), DMA-based data transfer, DAC operation, ADC-based frequency control, and analog signal conditioning.

## Future Improvements

Although the current implementation provides the main function generator capabilities, several improvements could be considered for future versions:

- **Arbitrary Waveform Generation:** Allow users to define and generate custom waveforms. The project can also be extended to read sensor data or other external signals and convert them into analog waveforms for visualization and analysis.
- **Improved User Interface:** Add a display to show the selected waveform, frequency, amplitude, and DC offset. And a keypad can be used instead of potentiometer knobs to provide more precise digital control.

- **Signal Quality:** Further optimize the output filtering and analog signal conditioning.
- **The STM32 DAC limitation:** The maximum DAC update rate limits the highest frequency that can be 
generated. As a solution we can replace the internal DAC with an external DAC with a higher update rate to extend the maximum output frequency.   
- **Additional:** Implement the system on a custom PCB.


## License

[Specify the license under which you are releasing your original project code.]

See the [LICENSE](LICENSE) file for the full license terms.

Third-party components, including STM32 HAL and CMSIS, remain subject to their respective licenses and copyright notices.


