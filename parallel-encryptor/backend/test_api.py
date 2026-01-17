import requests
import json

# Test the encryption API
url = "http://localhost:8000/api/encrypt"
data = {
    "algorithm": "aes",
    "mode": "encrypt",
    "inputText": "Hello World Test",
    "key": "0123456789abcdef0123456789abcdef",
    "useParallel": False,
    "parallelMode": "thread"
}

try:
    response = requests.post(url, json=data)
    print(f"Status Code: {response.status_code}")
    print(f"Response: {json.dumps(response.json(), indent=2)}")
except Exception as e:
    print(f"Error: {e}")
