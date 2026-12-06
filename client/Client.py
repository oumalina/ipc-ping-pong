import socket

def main():
    host = '127.0.0.1'
    port = 12345

    #чтобы не вызывать close()
    #два магических метода: __enter__() и __exit__(). Первый вызывается перед началом выполнения блока with, последний — после окончания его выполнения.
    with socket.socket(socket.AF_INET, socket.SOCK_STREAM) as client_socket:
        client_socket.connect((host, port))
        print("Успешное подключение к серверу")

        while True:
            message = input("Введите сообщение (или 'exit' для выхода): ")
            if message.lower() == 'exit':
                break
            client_socket.send(message.encode())
            response = client_socket.recv(1024)
            print(f"Ответ сервера: {response.decode()}")

if __name__ == "__main__":
    main()

# какая макс длина сообщения?
# кто может прерывать подключение?