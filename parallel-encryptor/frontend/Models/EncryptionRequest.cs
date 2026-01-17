namespace ParallelEncryptor.Models
{
    public class EncryptionRequest
    {
        public string Algorithm { get; set; } = "AES";
        public string Mode { get; set; } = "encrypt";
        public string InputText { get; set; } = "";
        public string Key { get; set; } = "";
        public bool UseParallel { get; set; } = false;
        public string ParallelMode { get; set; } = "thread";
    }

    public class EncryptionResponse
    {
        public bool Success { get; set; }
        public string Result { get; set; } = "";
        public string Error { get; set; } = "";
        public double ExecutionTime { get; set; }
    }
}