using Microsoft.AspNetCore.Mvc;
using ParallelEncryptor.Models;
using Newtonsoft.Json;
using System.Text;

namespace ParallelEncryptor.Controllers
{
    public class EncryptionController : Controller
    {
        private readonly ILogger<EncryptionController> _logger;
        private readonly IHttpClientFactory _httpClientFactory;
        private readonly IConfiguration _configuration;

        public EncryptionController(
            ILogger<EncryptionController> logger,
            IHttpClientFactory httpClientFactory,
            IConfiguration configuration)
        {
            _logger = logger;
            _httpClientFactory = httpClientFactory;
            _configuration = configuration;
        }

        public IActionResult Index()
        {
            return View();
        }

        [HttpPost]
        public async Task<IActionResult> ProcessEncryption([FromBody] EncryptionRequest request)
        {
            try
            {
                _logger.LogInformation("Received encryption request: {Algorithm} {Mode}", request.Algorithm, request.Mode);
                
                var httpClient = _httpClientFactory.CreateClient();
                var baseUrl = _configuration["BackendApi:BaseUrl"];
                
                _logger.LogInformation("Backend URL: {BaseUrl}", baseUrl);
                
                var jsonSettings = new JsonSerializerSettings
                {
                    ContractResolver = new Newtonsoft.Json.Serialization.CamelCasePropertyNamesContractResolver()
                };
                var json = JsonConvert.SerializeObject(request, jsonSettings);
                _logger.LogInformation("Serialized JSON: {Json}", json);
                var content = new StringContent(json, Encoding.UTF8, "application/json");
                
                var response = await httpClient.PostAsync($"{baseUrl}/api/encrypt", content);
                
                _logger.LogInformation("Backend response status: {StatusCode}", response.StatusCode);
                
                if (response.IsSuccessStatusCode)
                {
                    var resultJson = await response.Content.ReadAsStringAsync();
                    _logger.LogInformation("Backend response: {Response}", resultJson);
                    
                    var result = JsonConvert.DeserializeObject<EncryptionResponse>(resultJson);
                    return Json(result);
                }
                else
                {
                    var errorContent = await response.Content.ReadAsStringAsync();
                    _logger.LogError("Backend API error: {Error}", errorContent);
                    
                    return Json(new EncryptionResponse
                    {
                        Success = false,
                        Error = $"Backend API error: {response.StatusCode}"
                    });
                }
            }
            catch (Exception ex)
            {
                _logger.LogError(ex, "Error processing encryption request");
                return Json(new EncryptionResponse
                {
                    Success = false,
                    Error = ex.Message
                });
            }
        }
    }
}