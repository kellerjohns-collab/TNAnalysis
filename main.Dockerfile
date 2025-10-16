FROM gitlab-registry.cern.ch/tadej/os-containers/ubuntu-root:6.36.02

# Set TERM
ENV TERM=xterm-256color

# Install numpy
RUN apt-get update && apt-get install -y \
    python3-numpy \
 && rm -rf /var/lib/apt/lists/*

# Copy installation everything into the image.
COPY ci_install/ /

# Set up the environment setup script:
COPY modules/TNAnalysis/docker/analysis_setup.sh /root/

# Set up the message of the day:
COPY modules/TNAnalysis/docker/motd /etc/

# Start the image with BASH by default, after having printed the message
# of the day.
CMD cat /etc/motd && /bin/bash
