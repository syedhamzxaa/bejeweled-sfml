# Makes the three small sound effects used by the game (plain sine beeps).
# Run from the project folder:  python tools/make_sounds.py
import wave, struct, math

RATE = 22050

def tone(name, notes, volume=0.4):
    """notes = list of (frequency in Hz, length in seconds)"""
    frames = bytearray()
    for freq, length in notes:
        n = int(RATE * length)
        for i in range(n):
            fade = min(1.0, (n - i) / (RATE * 0.02))   # short fade-out, avoids clicks
            v = volume * fade * math.sin(2 * math.pi * freq * i / RATE)
            frames += struct.pack('<h', int(v * 32767))
    with wave.open(name, 'w') as f:
        f.setnchannels(1)
        f.setsampwidth(2)
        f.setframerate(RATE)
        f.writeframes(bytes(frames))

tone('sounds/swap.wav',  [(440, 0.06)])
tone('sounds/match.wav', [(523, 0.08), (659, 0.08), (784, 0.12)])
tone('sounds/bad.wav',   [(200, 0.15)])
