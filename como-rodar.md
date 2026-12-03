- Para compilar

Na pasta da prova, rode o comando abaixo. O script usa o compilador e as bibliotecas da pasta .ferramentas para gerar video.exe a partir de pipeline.cpp.

    powershell -NoProfile -ExecutionPolicy Bypass -File .\compilar.ps1

- Para rodar

No primeiro terminal, inicie o receptor na porta 5000.

    .\video.exe receber 5000

No segundo, inicie o transmissor.

    .\video.exe transmitir 127.0.0.1 5000 2000 500

Pedro Macedo Paronetto Faria Viana
2022.1.0028.0029.7