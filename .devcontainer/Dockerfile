FROM mcr.microsoft.com/devcontainers/cpp:1-debian-11

# Installation des dépendances X11
RUN apt-get update && apt-get install -y \
    libx11-6 \
    libxext6 \
    libxrender1 \
    libxtst6 \
    libxi6 \
    libsfml-dev

RUN dpkg --add-architecture arm64
