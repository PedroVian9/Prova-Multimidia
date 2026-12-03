```mermaid
flowchart LR
    A[Fuente de vídeo] --> B[Tee]
    B --> C[Gravação e armazenamento MP4 no repo]
    B --> D[Transmissão UDP]
    D --> E[Receptor]
    E --> F[Exibição do vídeo]
```