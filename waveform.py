import serial
import matplotlib.pyplot as plt

ser = serial.Serial('COM8', 9600, timeout=1)

while True:

    letter = input("Enter Letter: ")

    ser.write(letter.upper().encode())

    waveform = ""

    # read complete frame
    started = False

    while True:

        c = ser.read().decode(errors='ignore')

        if c == '<':
            started = True
            waveform = ""

        elif c == '>':
            break

        elif started:
            waveform += c

    print("Received bits:")
    print(waveform)

    # convert to graph data
    y = []

    for b in waveform:
        if b == '1':
            y.append(1)
        elif b == '0':
            y.append(0)

    plt.figure()
    plt.plot(y)
    plt.ylim(-0.2, 1.2)
    plt.title(f"Morse Waveform : {letter.upper()}")
    plt.xlabel("Samples")
    plt.ylabel("Logic Level")
    plt.show()