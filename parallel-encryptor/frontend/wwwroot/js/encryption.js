// Main encryption application logic

console.log('encryption.js loaded - starting initialization');

document.addEventListener('DOMContentLoaded', function () {
    console.log('DOMContentLoaded event fired');

    try {
        console.log('Initializing encryption app...');

        // Get all DOM elements
        const algorithmSelect = document.getElementById('algorithm');
        const modeSelect = document.getElementById('mode');
        const inputText = document.getElementById('inputText');
        const keyInput = document.getElementById('key');
        const useParallelCheckbox = document.getElementById('useParallel');
        const parallelModeGroup = document.getElementById('parallelModeGroup');
        const parallelModeSelect = document.getElementById('parallelMode');
        const useWasmCheckbox = document.getElementById('useWasm');
        const processBtn = document.getElementById('processBtn');
        const clearBtn = document.getElementById('clearBtn');
        const generateKeyBtn = document.getElementById('generateKeyBtn');
        const resultCard = document.getElementById('resultCard');
        const outputText = document.getElementById('outputText');
        const executionTimeDiv = document.getElementById('executionTime');
        const copyBtn = document.getElementById('copyBtn');
        const downloadBtn = document.getElementById('downloadBtn');

        // Verify critical elements exist
        if (!algorithmSelect || !modeSelect || !inputText || !processBtn) {
            console.error('Critical DOM elements not found. Check HTML structure.');
            return;
        }

        // Create loading overlay and error container
        const loadingOverlay = createLoadingOverlay();
        const errorContainer = createErrorContainer();
        document.body.appendChild(loadingOverlay);
        document.body.insertBefore(errorContainer, document.body.firstChild);

        // Helper functions first
        function updateKeyHint() {
            if (!algorithmSelect) return;

            const algorithm = algorithmSelect.value;
            const keyGroup = document.getElementById('keyGroup');
            const keyHint = keyGroup ? keyGroup.querySelector('.form-text') : null;

            if (keyHint) {
                switch (algorithm) {
                    case 'AES':
                        keyHint.textContent = 'AES-128: 32 hex chars, AES-256: 64 hex chars';
                        break;
                    case 'DES':
                        keyHint.textContent = 'DES: 16 hex chars (64-bit key)';
                        break;
                    case 'RSA':
                        keyHint.textContent = 'RSA uses public/private key pairs';
                        break;
                    default:
                        keyHint.textContent = 'Enter encryption key in hexadecimal format';
                }
            }
        }

        // Event listeners
        if (useParallelCheckbox && parallelModeGroup) {
            useParallelCheckbox.addEventListener('change', function () {
                parallelModeGroup.style.display = this.checked ? 'block' : 'none';
            });
        }

        algorithmSelect.addEventListener('change', function () {
            const keyGroup = document.getElementById('keyGroup');
            updateKeyHint();

            if (this.value === 'RSA') {
                if (keyGroup) {
                    keyGroup.style.display = 'none';
                }
            } else {
                if (keyGroup) {
                    keyGroup.style.display = 'block';
                }
            }
        });

        if (generateKeyBtn) {
            generateKeyBtn.addEventListener('click', generateRandomKey);
        }

        if (processBtn) {
            processBtn.addEventListener('click', processEncryption);
        }

        if (clearBtn) {
            clearBtn.addEventListener('click', clearForm);
        }

        if (copyBtn) {
            copyBtn.addEventListener('click', copyToClipboard);
        }

        if (downloadBtn) {
            downloadBtn.addEventListener('click', downloadResult);
        }

        // Initialize key hint
        updateKeyHint();

        function generateRandomKey() {
            const algorithm = algorithmSelect.value;
            let keyLength;

            switch (algorithm) {
                case 'AES':
                    keyLength = 32; // AES-128
                    break;
                case 'DES':
                    keyLength = 16; // DES
                    break;
                case 'RSA':
                    alert('RSA key generation is handled separately');
                    return;
                default:
                    return;
            }

            const randomBytes = new Uint8Array(keyLength / 2);
            crypto.getRandomValues(randomBytes);

            const hexKey = Array.from(randomBytes)
                .map(b => b.toString(16).padStart(2, '0'))
                .join('');

            keyInput.value = hexKey;
        }

        async function processEncryption() {
            console.log('Process button clicked!');

            const algorithm = algorithmSelect.value;
            const mode = modeSelect.value;
            const input = inputText.value.trim();
            const key = keyInput.value.trim();
            const useParallel = useParallelCheckbox.checked;
            const parallelMode = parallelModeSelect.value;
            const useWasm = useWasmCheckbox.checked;

            console.log('Form values:', { algorithm, mode, input: input.substring(0, 20), key: key.substring(0, 10), useParallel, parallelMode, useWasm });

            // Clear previous errors
            clearErrors();

            if (!input) {
                showError('Please enter input text');
                inputText.focus();
                return;
            }

            if (!key && algorithm !== 'RSA') {
                showError('Please enter an encryption key');
                keyInput.focus();
                return;
            }

            processBtn.disabled = true;
            processBtn.textContent = 'Processing...';
            showLoading();

            const startTime = performance.now();

            try {
                let result;

                if (useWasm) {
                    result = await processWithWasm(algorithm, mode, input, key);
                } else {
                    result = await processWithBackend(algorithm, mode, input, key, useParallel, parallelMode);
                }

                const endTime = performance.now();
                const executionTime = (endTime - startTime).toFixed(2);

                outputText.value = result;
                executionTimeDiv.textContent = `${executionTime} ms`;
                resultCard.style.display = 'block';

                // Scroll to result
                resultCard.scrollIntoView({ behavior: 'smooth', block: 'nearest' });

            } catch (error) {
                showError('Error: ' + error.message);
                console.error(error);
            } finally {
                hideLoading();
                processBtn.disabled = false;
                processBtn.textContent = '🚀 Process';
            }
        }

        async function processWithWasm(algorithm, mode, input, key) {
            switch (algorithm) {
                case 'AES':
                    return mode === 'encrypt'
                        ? await wasmAesEncrypt(input, key)
                        : await wasmAesDecrypt(input, key);

                case 'DES':
                    return mode === 'encrypt'
                        ? await wasmDesEncrypt(input, key)
                        : await wasmDesDecrypt(input, key);

                case 'RSA':
                    throw new Error('RSA not yet supported in WebAssembly');

                default:
                    throw new Error('Unknown algorithm');
            }
        }

        async function processWithBackend(algorithm, mode, input, key, useParallel, parallelMode) {
            const requestData = {
                algorithm: algorithm,
                mode: mode,
                inputText: input,
                key: key,
                useParallel: useParallel,
                parallelMode: parallelMode
            };

            console.log('Sending request to backend:', requestData);

            const response = await fetch('/Encryption/ProcessEncryption', {
                method: 'POST',
                headers: {
                    'Content-Type': 'application/json'
                },
                body: JSON.stringify(requestData)
            });

            console.log('Response status:', response.status);

            if (!response.ok) {
                const errorText = await response.text();
                console.error('Backend error:', errorText);
                throw new Error(`Backend request failed: ${response.status}`);
            }

            const data = await response.json();
            console.log('Response data:', data);

            if (!data.success) {
                throw new Error(data.error || 'Processing failed');
            }

            return data.result;
        }

        function clearForm() {
            inputText.value = '';
            keyInput.value = '';
            outputText.value = '';
            resultCard.style.display = 'none';
        }

        async function copyToClipboard() {
            try {
                if (navigator.clipboard && navigator.clipboard.writeText) {
                    await navigator.clipboard.writeText(outputText.value);
                } else {
                    // Fallback for older browsers
                    outputText.select();
                    document.execCommand('copy');
                }

                const originalText = copyBtn.textContent || '📋 Copy to Clipboard';
                const originalBg = copyBtn.style.background;
                copyBtn.textContent = '✓ Copied!';
                copyBtn.style.background = 'linear-gradient(135deg, #28a745 0%, #218838 100%)';

                setTimeout(() => {
                    copyBtn.textContent = originalText;
                    if (originalBg) {
                        copyBtn.style.background = originalBg;
                    } else {
                        copyBtn.style.background = '';
                    }
                }, 2000);
            } catch (error) {
                showError('Failed to copy to clipboard: ' + error.message);
            }
        }

        function downloadResult() {
            const content = outputText.value;
            const blob = new Blob([content], { type: 'text/plain' });
            const url = URL.createObjectURL(blob);
            const a = document.createElement('a');
            a.href = url;
            a.download = 'encrypted_result.txt';
            document.body.appendChild(a);
            a.click();
            document.body.removeChild(a);
            URL.revokeObjectURL(url);
        }

        function createLoadingOverlay() {
            const overlay = document.createElement('div');
            overlay.id = 'loadingOverlay';
            overlay.className = 'loading-overlay';
            overlay.style.display = 'none';
            overlay.innerHTML = `
            <div class="loading-content">
                <div class="spinner"></div>
                <p style="margin-top: 1rem; color: #667eea; font-weight: 600;">Processing your encryption request...</p>
            </div>
        `;
            return overlay;
        }

        function createErrorContainer() {
            const container = document.createElement('div');
            container.id = 'errorContainer';
            container.style.position = 'fixed';
            container.style.top = '80px';
            container.style.right = '20px';
            container.style.zIndex = '10000';
            container.style.maxWidth = '400px';
            container.style.width = '100%';
            return container;
        }

        function showLoading() {
            const overlay = document.getElementById('loadingOverlay');
            if (overlay) {
                overlay.style.display = 'flex';
            }
        }

        function hideLoading() {
            const overlay = document.getElementById('loadingOverlay');
            if (overlay) {
                overlay.style.display = 'none';
            }
        }

        function showError(message) {
            const container = document.getElementById('errorContainer');
            const alert = document.createElement('div');
            alert.className = 'alert alert-error';
            alert.innerHTML = `
            <strong>Error:</strong> ${message}
            <button class="alert-close" onclick="this.parentElement.remove()">&times;</button>
        `;
            container.appendChild(alert);

            // Auto-remove after 5 seconds
            setTimeout(() => {
                if (alert.parentElement) {
                    alert.style.animation = 'slideInRight 0.5s ease reverse';
                    setTimeout(() => alert.remove(), 500);
                }
            }, 5000);
        }

        function showSuccess(message) {
            const container = document.getElementById('errorContainer');
            const alert = document.createElement('div');
            alert.className = 'alert alert-success';
            alert.innerHTML = `
            <strong>Success:</strong> ${message}
            <button class="alert-close" onclick="this.parentElement.remove()">&times;</button>
        `;
            container.appendChild(alert);

            // Auto-remove after 3 seconds
            setTimeout(() => {
                if (alert.parentElement) {
                    alert.style.animation = 'slideInRight 0.5s ease reverse';
                    setTimeout(() => alert.remove(), 500);
                }
            }, 3000);
        }

        function clearErrors() {
            const container = document.getElementById('errorContainer');
            if (container) {
                container.innerHTML = '';
            }
        }

        console.log('Encryption app initialized successfully');

    } catch (error) {
        console.error('Error initializing encryption app:', error);
        alert('Error loading encryption interface: ' + error.message);
    }
});