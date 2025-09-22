FROM ubuntu:24.04

ENV DEBIAN_FRONTEND=noninteractive

# Set timezone to avoid tzdata prompt
RUN apt-get update && \
    apt-get install -y tzdata && \
    ln -fs /usr/share/zoneinfo/Etc/UTC /etc/localtime && \
    dpkg-reconfigure -f noninteractive tzdata

# Install system tools needed for building C++ projects
RUN apt-get update && apt-get install -y --no-install-recommends \
    build-essential \
    wget \
    curl \
    git \
    ca-certificates \
    software-properties-common \
    clang-format \
    cppcheck \
    libopencv-dev \
    llvm \
    cmake \
    net-tools \
    x11-apps

# Activate color prompt
RUN sed -i 's/#force_color_prompt=yes/force_color_prompt=yes/' ~/.bashrc

# Set default working directory
WORKDIR /workspace

# Default command
CMD [ "bash" ]
