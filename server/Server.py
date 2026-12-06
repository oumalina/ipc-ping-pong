import socket #менеджер контекста
import threading

def handle_client(connection):
    try:
        # Отправляем подтверждение (ping)
        connection.send(b"Ping")
        # Ждём ответ (pong)
        response = connection.recv(1024)
        print(f"Получено: {response.decode()}")
    except Exception as e:
        print(f"Ошибка: {e}")
    finally:
        connection.close()

def main():
    host = '127.0.0.1' # localhost 
    port = 12345

    with socket.socket(socket.AF_INET, socket.SOCK_STREAM) as server_socket:
        server_socket.bind((host, port))
        server_socket.listen()
        print(f"Сервер запущен на {host}:{port}, ожидание подключения...")

        while True: # Неограниченное число подключений
            client_socket, addr = server_socket.accept()
            print(f"Подключено: {addr}")
            # Создаём поток для обработки клиента
            threading.Thread(target=handle_client, args=(client_socket,)).start()

if __name__ == "__main__":
    main()