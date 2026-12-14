import sounddevice as sd

import numpy as np
import whisper
import os

def clear_terminal():
    # Check the operating system
    if os.name == 'nt':  # For Windows
        os.system('cls')
    else:  # For macOS and Linux
        os.system('clear')

def speech_to_text():
# Parameters
    duration = 7 # Duration of recording in seconds
    sample_rate = 16000  # Whisper expects 16 kHz audio

    # Record audio
    print("Recording...")
    audio_data = sd.rec(int(duration * sample_rate), samplerate=sample_rate, channels=1, dtype='float32')
    sd.wait()  # Wait until recording is finished
    print("Recording finished!")

    # Convert to a format Whisper can process
    audio_data = np.squeeze(audio_data)  # Remove unnecessary dimensions

    # Load Whisper model
    model = whisper.load_model("base")  # Options: tiny, base, small, medium, large

    # Transcribe audio
    print("Transcribing...")
    result = model.transcribe(audio_data)
    clear_terminal()
    print("Transcription:")
    print(result["text"])
    return(result["text"])

if __name__ == "__main__":
    speech_to_text()



