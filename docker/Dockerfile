FROM ubuntu:noble

# Prevent interactive prompts during package installation
ENV DEBIAN_FRONTEND=noninteractive

RUN apt-get update && \
    apt-get install -y minisat tmux neovim valgrind g++ && \
    rm -rf /var/lib/apt/lists/*

WORKDIR /project
COPY src ./src
WORKDIR /project/src

CMD ["tmux"]
