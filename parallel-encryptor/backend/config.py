import os

class Config:
    # API Configuration
    API_HOST = os.getenv("API_HOST", "0.0.0.0")
    API_PORT = int(os.getenv("API_PORT", 8000))
    
    # Encryptor binary path
    ENCRYPTOR_PATH = os.getenv("ENCRYPTOR_PATH", "./encryptor")
    
    # MPI Configuration
    MPI_NUM_PROCESSES = int(os.getenv("MPI_NUM_PROCESSES", 4))
    
    # Security
    MAX_INPUT_SIZE = 1024 * 1024  # 1MB
    REQUEST_TIMEOUT = 30  # seconds