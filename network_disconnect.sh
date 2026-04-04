sudo iptables -A OUTPUT -p tcp -d 59.46.194.38 --dport 41207 -j REJECT --reject-with tcp-reset
sudo iptables -A INPUT  -p tcp -s 59.46.194.38 --sport 41207 -j REJECT --reject-with tcp-reset
