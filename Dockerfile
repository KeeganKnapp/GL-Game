FROM node:22-slim

RUN apt-get update && apt-get install -y --no-install-recommends \
    iptables ipset iproute2 dnsutils aggregate \
    curl ca-certificates git jq openssh-client \
    tmux \
    sudo \
    && rm -rf /var/lib/apt/lists/* \
    && echo 'glutgame ALL=(ALL) NOPASSWD:ALL' > /etc/sudoers.d/glutgame \
    && chmod 0440 /etc/sudoers.d/glutgame

RUN npm install -g @anthropic-ai/claude-code

RUN useradd -m -s /bin/bash glutgame
COPY init-firewall.sh /usr/local/bin/init-firewall.sh
RUN chmod +x /usr/local/bin/init-firewall.sh

#RUN mkdir -p /home/glutgame/.ssh && chmod 700 /home/glutgame/.ssh
#COPY ssh_config /home/glutgame/.ssh/config
#RUN chown -R glutgame:glutgame /home/glutgame/.ssh && chmod 600 /home/glutgame/.ssh/config

WORKDIR /workspace
