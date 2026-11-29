FROM mcr.microsoft.com/devcontainers/base:ubuntu-24.04

ARG LEETGO_VERSION=1.5.2
RUN apt-get update \
    && apt-get install -y --no-install-recommends g++ gdb python3 python3-venv python3-pip curl ca-certificates \
    && rm -rf /var/lib/apt/lists/*

RUN set -eux; \
    case "$(uname -m)" in x86_64) arch=x86_64 ;; aarch64) arch=arm64 ;; *) exit 1 ;; esac; \
    archive="leetgo_linux_${arch}.tar.gz"; \
    url="https://github.com/j178/leetgo/releases/download/v${LEETGO_VERSION}"; \
    tmp="$(mktemp -d)"; cd "$tmp"; \
    curl -fsSLO "$url/$archive"; \
    curl -fsSLO "$url/checksums.txt"; \
    grep -E "[[:space:]]${archive}$" checksums.txt | sha256sum -c -; \
    tar -xzf "$archive" leetgo; \
    install -m 0755 leetgo /usr/local/bin/leetgo; \
    cd /; rm -rf "$tmp"; \
    leetgo --version; g++ --version; python3 --version
