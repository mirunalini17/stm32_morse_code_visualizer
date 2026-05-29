# STM32 MORSE CODE VISUALIZER

# Description 
  This is improved version of "MORSE CODE USING STM32" in which the project demonstrates the Morse code waveform generation using the STM32 Blue Pill microcontroller and real-time waveform visualization using Python.

  The system converts user-entered characters into Morse code signals and transmits the corresponding digital waveform through UART communication. Python receives the waveform data and plots the digital signal representation.

# Hardware and Software used 

 "Everything same as the before version"

 # Methodology

  1. User Input
        The user enters a character (A–Z) in the Python terminal.
        Example:A
  2. UART Communication
        Python sends the character to STM32 using UART communication at 9600 baud.
  3. Morse Code Encoding
        STM32 converts the character into Morse code using a lookup table.
        Example:
        Character	Morse Code
           A	       .-
  4. Waveform Generation
        The Morse symbols are converted into digital waveform samples.

        Dot Representation
            A dot is represented using a short HIGH pulse.
                   11111111111111111111
                   20 logic HIGH samples
            followed by LOW spacing samples
        Dash Representation

            A dash is represented using a long HIGH pulse.

                   111111111111111111111111111111111111111111111111111111111111
                   60 logic HIGH samples
            followed by LOW spacing samples
  5. Symbol Spacing

        LOW samples represent spacing between Morse symbols.

                   00000000000000000000

       This creates visible waveform separation.

       Example Input:A
               Morse code:.-

       Generated waveform bits:

       11111111111111111111000000000000000000111111111111111111111111111111111111111111111111111111111100000000000000000000
     Python Waveform Visualization

           Python receives the waveform bit stream from STM32 and plots the digital waveform using Matplotlib.
           The waveform graph visually represents:

           HIGH pulses for Morse signals
           LOW pulses for spacing

# Future Improvements
Full word transmission
Real-time oscilloscope-style UI
Morse decoder
Adjustable transmission speed
Signal timing analysis
Save waveform images

# Conclusion
   This project demonstrates how embedded systems can generate and visualize digital communication waveforms using simple UART-based data transmission and software plotting techniques