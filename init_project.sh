#!/bin/bash

mkdir -p parallel-encryptor/{src/{core,parallel,wasm},backend,frontend/{Controllers,Models,Views/{Shared,Encryption},wwwroot/{css,js,wasm}},docs,tests,scripts}

touch parallel-encryptor/README.md
touch parallel-encryptor/CMakeLists.txt
touch parallel-encryptor/Makefile
touch parallel-encryptor/build_wasm.sh
touch parallel-encryptor/.gitignore

touch parallel-encryptor/src/core/{rsa.c,rsa.h,aes.c,aes.h,des.c,des.h,utils.c,utils.h}
touch parallel-encryptor/src/parallel/{mpi_controller.c,mpi_controller.h,thread_pool.c,thread_pool.h}
touch parallel-encryptor/src/wasm/{wasm_bindings.c,wasm_bindings.h}
touch parallel-encryptor/src/main.c

touch parallel-encryptor/backend/{app.py,requirements.txt,config.py}

touch parallel-encryptor/frontend/{ParallelEncryptor.csproj,Program.cs,appsettings.json}
touch parallel-encryptor/frontend/Controllers/EncryptionController.cs
touch parallel-encryptor/frontend/Models/EncryptionRequest.cs
touch parallel-encryptor/frontend/Views/Shared/_Layout.cshtml
touch parallel-encryptor/frontend/Views/Encryption/Index.cshtml
touch parallel-encryptor/frontend/wwwroot/css/site.css
touch parallel-encryptor/frontend/wwwroot/js/{encryption.js,wasm-loader.js}

touch parallel-encryptor/docs/{architecture.md,parallelism.md,wasm.md}
touch parallel-encryptor/tests/{test_rsa.c,test_aes.c,test_des.c}
touch parallel-encryptor/scripts/{run_mpi.sh,build_all.sh,test_all.sh}
