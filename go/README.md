# Лабораторная работа №3 — Go (на основе ЛР1)

Сохранены пять исходных структур из ЛР1: массив, односвязный и двусвязный списки, стек и очередь.
Хеш-таблица взята из ЛР3, изменено только имя пакета на main. Дерево отсутствует по просьбе автора.
Старый интерфейс команд --file/--query сохранён; добавлены команды HPUT, HGET, HDEL, HLEN, HPRINT.
Также добавлены команды удаления перед/после значения для списков.

## Подготовка и запуск

```bash
go mod tidy
gofmt -w *.go
go vet ./...
go build -o app .
./app --file example.txt --query 'MPUSH a1 10'
./app --file example.txt --query 'HPUT h1 key value'
cat example.txt
./app --file example.txt --query 'PRINT'
```

Сохранение и загрузка выполняются в Registry.Save/Load (registry.go).
Обычные строки сохраняются в виде M_a1 : 10,20; специальные значения записываются
JSON-массивом в той же строке. Хеш-таблица сохраняет пары ключ/значение,
при загрузке вновь строится с линейным пробированием (метод 1, как в CLI).

## Тестирование и покрытие

```bash
go test -v -count=1 ./...
go test -count=1 -coverprofile=coverage.out ./...
go tool cover -func=coverage.out
go tool cover -html=coverage.out -o coverage.html
xdg-open coverage.html
```

## Бенчмарки

```bash
go test -run='^$' -bench=. -benchmem ./...
```

Покрытие нужно измерить после сборки на установленном Go. Старые показатели ЛР3
не относятся к новой реализации.

## Бинарная сериализация

Для .bin автоматически используются методы SaveBinary и LoadBinary
(binary_storage.go, пакет encoding/binary). Для .txt остаётся текстовый формат.
Формат Go GSB1 независим от формата C++ DSB1. Старые файлы GSL1 читаются; при последующей записи используются GSB1.
Сохраняются все шесть видов структур, в том числе оба списка. Адреса указателей
в файл не записываются: узлы восстанавливаются при загрузке.

```bash
./app --file lists.bin --query 'FPUSH f1 Apple'
./app --file lists.bin --query 'FPUSH f1 Orange'
./app --file lists.bin --query 'LPUSH l1 10'
./app --file lists.bin --query 'LPUSH l1 20'
hexdump -C lists.bin
./app --file lists.bin --query 'FPRINT f1'
./app --file lists.bin --query 'LPRINT l1'
./app --file lists.bin --query 'LPRINTB l1'
go test -v -count=1 -run '^TestBinary'
```
