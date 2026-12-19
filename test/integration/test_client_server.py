import os
import select
import socket
import subprocess
import time
from pathlib import Path

import pytest

ROOT = Path(__file__).resolve().parents[2]
PORT = 8000
# Must match RECV_MESSAGE_LENGTH in src/server/c/server_handler.c
BUFFER_SIZE = 64
TIMEOUT_SECONDS = 5


@pytest.fixture(scope="session")
def binaries(tmp_path_factory):
	build_dir = tmp_path_factory.mktemp("build")
	server = build_dir / "server"
	client = build_dir / "client"
	server_sources = [ROOT / "src/server/c" / name for name in ("main.c", "server.c", "server_handler.c")]
	subprocess.run(["cc", "-o", server, *server_sources], check=True)
	subprocess.run(["cc", "-o", client, ROOT / "src/client/c/client.c"], check=True)
	return server, client


@pytest.fixture
def server(binaries):
	process = subprocess.Popen([binaries[0]], stdout=subprocess.PIPE)
	deadline = time.monotonic() + TIMEOUT_SECONDS
	while True:
		try:
			socket.create_connection(("127.0.0.1", PORT), timeout=1).close()
			break
		except OSError:
			assert time.monotonic() < deadline, "server never started listening"
			time.sleep(0.05)
	yield process
	process.terminate()
	process.wait()
	process.stdout.close()


def received_messages(server, count):
	"""Reads the messages the server reports receiving, until `count` of them have arrived."""
	output = ""
	deadline = time.monotonic() + TIMEOUT_SECONDS
	while time.monotonic() < deadline:
		messages = [line.removeprefix("received: ") for line in output.splitlines() if line.startswith("received: ")]
		if len(messages) >= count:
			return messages
		if select.select([server.stdout], [], [], 0.1)[0]:
			output += os.read(server.stdout.fileno(), 65536).decode()
	return messages


@pytest.mark.parametrize(
	"message_length",
	[BUFFER_SIZE - 1, BUFFER_SIZE, BUFFER_SIZE + 1, 3 * BUFFER_SIZE],
	ids=["shorter_than_buffer", "equal_to_buffer", "longer_than_buffer", "several_buffers_long"],
)
def test_client_publishes_message_to_server(binaries, server, message_length):
	# A client publishes a message of any length and the server receives it intact
	message = ("0123456789" * 100)[:message_length]

	client = subprocess.run(
		[binaries[1]], input=f"{message}\n-1\n", capture_output=True, text=True, timeout=TIMEOUT_SECONDS
	)
	messages = received_messages(server, count=2)

	assert client.returncode == 0
	assert client.stdout == f"sent: {message}\nsent: -1\n"
	assert messages == [message, "-1"]
