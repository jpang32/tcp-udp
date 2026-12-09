import argparse
import socket

def main():

    s = socket.socket()

    # Gets hostname of
    s.connect((socket.gethostname(), 8000))

    message = ""
    while(message != "-1"):
        message = input()
        s.sendall(message.encode())
        print(f"sent: {message}")

    s.close()

if __name__ == "__main__":
    # arg_parser = argparse.ArgumentParser()

    # arg_parser.add_argument("-m", "--message", type=str)
    # args = arg_parser.parse_args()

    main()