#!/bin/sh
# Runs the already built monitor on an EC2 instance and streams its output here.
#
# Usage: remote.sh [instance-id] [region]
#   INSTANCE_ID, AWS_REGION  used when the arguments are not given
#   SSH_USER                 login on the instance (default: ubuntu)
#   REMOTE_MONITOR           path of the binary on the instance
#                            (default: tcp-udp/monitor/build/monitor)
#
# The only AWS call is a read-only address lookup. Nothing is created, started,
# stopped or modified. Only monitor output goes to stdout.
set -eu

instance_id=${1:-${INSTANCE_ID:-}}
region=${2:-${AWS_REGION:-}}
ssh_user=${SSH_USER:-ubuntu}
remote_monitor=${REMOTE_MONITOR:-tcp-udp/monitor/build/monitor}

if [ -z "$instance_id" ] || [ -z "$region" ]; then
    echo "usage: $0 instance-id region (or set INSTANCE_ID and AWS_REGION)" >&2
    exit 2
fi

address=$(aws ec2 describe-instances \
    --instance-ids "$instance_id" \
    --region "$region" \
    --query 'Reservations[0].Instances[0].PublicIpAddress' \
    --output text)

# The CLI prints "None" for a missing value, e.g. when the instance is stopped.
if [ -z "$address" ] || [ "$address" = "None" ]; then
    echo "$0: $instance_id has no public address (is it running?)" >&2
    exit 1
fi

# -n: read nothing from our stdin, which belongs to the TUI.
# BatchMode: fail instead of prompting for a password or host key.
exec ssh -n -o BatchMode=yes "$ssh_user@$address" "$remote_monitor"
