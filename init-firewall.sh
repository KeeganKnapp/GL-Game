#!/bin/bash
set -euo pipefail

# -F/-X only touch the "filter" table, so Docker's internal DNS NAT rules
# (nat table, 127.0.0.11) are never flushed.
iptables -F
iptables -X
iptables -P INPUT DROP
iptables -P FORWARD DROP
iptables -P OUTPUT DROP

# Block IPv6 too, if present
ip6tables -P INPUT DROP 2>/dev/null || true
ip6tables -P FORWARD DROP 2>/dev/null || true
ip6tables -P OUTPUT DROP 2>/dev/null || true

# Loopback + established connections
iptables -A INPUT -i lo -j ACCEPT
iptables -A OUTPUT -o lo -j ACCEPT
iptables -A INPUT -m state --state ESTABLISHED,RELATED -j ACCEPT
iptables -A OUTPUT -m state --state ESTABLISHED,RELATED -j ACCEPT

# Published port
iptables -A INPUT -p tcp --dport 8080 -j ACCEPT

# DNS
iptables -A OUTPUT -p udp --dport 53 -j ACCEPT
iptables -A OUTPUT -p tcp --dport 53 -j ACCEPT

ipset create allowed-domains hash:ip 2>/dev/null || ipset flush allowed-domains

DOMAINS=(
  api.anthropic.com
  statsig.anthropic.com
  oauth2.googleapis.com
  www.googleapis.com
  accounts.google.com
  deb.debian.org
  security.debian.org
  download.nextcloud.com
  apps.nextcloud.com
  acme-v02.api.letsencrypt.org
  github.com
  objects.githubusercontent.com
  codeload.github.com
)

whitelist() {
  local domain=$1
  local pass ips all_ips=""
  # Query several times: front-ends round-robin across a large pool, so one
  # dig snapshot often misses the IP a later connection lands on.
  for pass in 1 2 3 4 5 6 7 8; do
    ips=$(dig +short "$domain" A | grep -E '^[0-9]+\.[0-9]+\.[0-9]+\.[0-9]+$' || true)
    all_ips="$all_ips
$ips"
  done
  all_ips=$(echo "$all_ips" | sort -u | grep -v '^$' || true)
  if [ -z "$all_ips" ]; then
    echo "WARN: no A record for $domain, skipping" >&2
    return
  fi
  for ip in $all_ips; do
    ipset add allowed-domains "$ip" 2>/dev/null || true
  done
  echo "whitelisted $domain -> $(echo "$all_ips" | wc -l) IP(s)"
}

for d in "${DOMAINS[@]}"; do whitelist "$d"; done

iptables -A OUTPUT -m set --match-set allowed-domains dst -j ACCEPT
iptables -A OUTPUT -p tcp --dport 443 -m set --match-set allowed-domains dst -j ACCEPT
iptables -A OUTPUT -j REJECT --reject-with icmp-admin-prohibited

# IPs rotate with short DNS TTLs, so keep re-resolving in the background.
# The ipset only grows, so this is safe to run indefinitely.
refresh_whitelist_loop() {
  while true; do
    sleep 60
    for d in "${DOMAINS[@]}"; do whitelist "$d" >/dev/null; done
  done
}
refresh_whitelist_loop &
disown

# Sanity check
echo "Testing firewall..."
if curl -s --max-time 3 https://example.com >/dev/null 2>&1; then
  echo "FAIL: example.com reachable, firewall not working"
  exit 1
fi
if ! curl -s --max-time 5 https://api.anthropic.com >/dev/null 2>&1; then
  echo "WARN: api.anthropic.com not reachable, check whitelist"
fi
if ! curl -s --max-time 5 https://oauth2.googleapis.com >/dev/null 2>&1; then
  echo "WARN: oauth2.googleapis.com not reachable, check whitelist"
fi
echo "Firewall active."
