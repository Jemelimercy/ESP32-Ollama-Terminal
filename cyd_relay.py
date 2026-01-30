from flask import Flask, request
import requests

app = Flask(__name__)

# The IP of your computer running Ollama
OLLAMA_URL = "http://localhost:11434/api/generate"

@app.route('/ask', methods=['GET'])
def ask():
    prompt = request.args.get('prompt', 'Hello')
    payload = {
        "model": "tinydolphin",
        "prompt": prompt,
        "stream": False
    }
    
    try:
        response = requests.post(OLLAMA_URL, json=payload)
        # We only send the response text back to the CYD to save memory
        return response.json().get('response', 'No response')
    except Exception as e:
        return f"Error: {str(e)}"

if __name__ == '__main__':
    # Run on port 5000 and allow all devices on your Wi-Fi to connect
    app.run(host='0.0.0.0', port=5000, debug=True)