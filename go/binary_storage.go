package main

import (
	"bytes"
	"encoding/binary"
	"errors"
	"os"
)

// Формат GSB1: сигнатура, число структур, затем тип, имя,
// число значений и значения каждой структуры.
const binaryMagic = "GSB1"
const oldListMagic = "GSL1"
const binaryLimit = 1000000

func writeNumber(out *bytes.Buffer, n int) error {
	if n < 0 || n > binaryLimit {
		return errors.New("number exceeds limit")
	}
	var data [4]byte
	binary.LittleEndian.PutUint32(data[:], uint32(n))
	out.Write(data[:])
	return nil
}

func readNumber(in *bytes.Reader) (int, error) {
	var n uint32
	if err := binary.Read(in, binary.LittleEndian, &n); err != nil {
		return 0, err
	}
	if n > binaryLimit {
		return 0, errors.New("number exceeds limit")
	}
	return int(n), nil
}

func writeString(out *bytes.Buffer, value string) error {
	if err := writeNumber(out, len(value)); err != nil {
		return err
	}
	out.WriteString(value)
	return nil
}

func readString(in *bytes.Reader) (string, error) {
	n, err := readNumber(in)
	if err != nil {
		return "", err
	}
	if n > in.Len() {
		return "", errors.New("truncated string")
	}
	data := make([]byte, n)
	if n > 0 {
		in.Read(data)
	}
	return string(data), nil
}

// SaveBinary записывает значения узлов, а не адреса указателей.
func (r *Registry) SaveBinary(filename string) error {
	var out bytes.Buffer
	out.WriteString(binaryMagic)
	if err := writeNumber(&out, len(r.entries)); err != nil {
		return err
	}
	for _, e := range r.entries {
		out.WriteByte(e.Type)
		if err := writeString(&out, e.Name); err != nil {
			return err
		}
		values := entryValues(e)
		if err := writeNumber(&out, len(values)); err != nil {
			return err
		}
		for _, value := range values {
			if err := writeString(&out, value); err != nil {
				return err
			}
		}
	}
	return os.WriteFile(filename, out.Bytes(), 0600)
}

// LoadBinary восстанавливает узлы и связи с помощью обычных операций Push.
func (r *Registry) LoadBinary(filename string) error {
	raw, err := os.ReadFile(filename)
	if err != nil {
		return err
	}
	if len(raw) < 4 {
		return errors.New("invalid binary format")
	}
	magic := string(raw[:4])
	if magic != binaryMagic && magic != oldListMagic {
		return errors.New("invalid binary format")
	}
	in := bytes.NewReader(raw[4:])
	count, err := readNumber(in)
	if err != nil {
		return err
	}

	// Не меняем текущие структуры, пока весь файл не прочитан.
	tmp := &Registry{}
	for i := 0; i < count; i++ {
		// В старом формате GSL1 все записи — односвязные списки,
		// поэтому отдельного байта типа там нет.
		typ := byte('F')
		if magic == binaryMagic {
			typ, err = in.ReadByte()
			if err != nil {
				return err
			}
		}
		name, err := readString(in)
		if err != nil {
			return err
		}
		if tmp.Find(name) != nil {
			return errors.New("duplicate structure name")
		}
		e := tmp.GetOrCreate(name, typ)
		if e == nil {
			return errors.New("invalid structure")
		}
		n, err := readNumber(in)
		if err != nil {
			return err
		}
		if (typ == 'H' && n%2 != 0) || n > in.Len()/4 {
			return errors.New("invalid item count")
		}
		values := make([]string, 0, n)
		for j := 0; j < n; j++ {
			value, err := readString(in)
			if err != nil {
				return err
			}
			values = append(values, value)
		}
		restoreValues(e, values)
	}
	if in.Len() != 0 {
		return errors.New("extra bytes")
	}
	r.entries = tmp.entries
	return nil
}
