package main

import (
	"encoding/json"
	"fmt"
	"os"
	"strings"
)

type Entry struct {
	Name string
	Type byte // 'M','F','L','S','Q','H'
	Arr  Array
	Fwd  SList
	Dbl  DList
	Stk  Stack
	Que  Queue
	Hash *HashTable
}

type Registry struct {
	entries []*Entry
}

func (r *Registry) Find(name string) *Entry {
	for _, e := range r.entries {
		if e.Name == name {
			return e
		}
	}
	return nil
}

func (r *Registry) GetOrCreate(name string, typ byte) *Entry {
	e := r.Find(name)
	if e != nil {
		if e.Type != typ {
			fmt.Printf("ERROR: name '%s' used for another type\n", name)
			return nil
		}
		return e
	}
	if !strings.ContainsRune("MFLSQH", rune(typ)) || name == "" || strings.ContainsAny(name, ":\r\n") {
		return nil
	}
	e = &Entry{Name: name, Type: typ}
	if typ == 'H' {
		e.Hash = NewHashTable(11, 1)
	}
	r.entries = append(r.entries, e)
	return e
}

func (r *Registry) Save(filename string) {
	if strings.HasSuffix(filename, ".bin") {
		if err := r.SaveBinary(filename); err != nil {
			fmt.Println("ERROR: cannot save binary file:", err)
		}
		return
	}
	file, err := os.Create(filename)
	if err != nil {
		fmt.Println("ERROR: cannot save file")
		return
	}
	defer file.Close()

	for _, e := range r.entries {
		prefix := string(e.Type) + "_"
		line := prefix + e.Name + " : "

		parts := entryValues(e)
		line += encodeParts(parts)
		if _, err := file.WriteString(line + "\n"); err != nil {
			fmt.Println("ERROR: cannot write file")
			return
		}
	}
}

func (r *Registry) Load(filename string) error {
	if strings.HasSuffix(filename, ".bin") {
		err := r.LoadBinary(filename)
		if os.IsNotExist(err) {
			return nil
		}
		return err
	}
	raw, err := os.ReadFile(filename)
	if os.IsNotExist(err) {
		return nil
	}
	if err != nil {
		return err
	}
	r.entries = nil
	for _, line := range strings.Split(string(raw), "\n") {
		r.parseLine(strings.TrimSuffix(line, "\r"))
	}
	return nil
}

// Обычные значения сохраняем как раньше; специальные — в JSON-массиве,
// чтобы запятые, пробелы, пустые строки и переводы строк не терялись.
func encodeParts(parts []string) string {
	for _, v := range parts {
		if v == "" || strings.TrimSpace(v) != v || strings.ContainsAny(v, ",\r\n") || strings.HasPrefix(v, "[") {
			raw, _ := json.Marshal(parts)
			return string(raw)
		}
	}
	return strings.Join(parts, ",")
}

func decodeParts(text string) ([]string, bool) {
	if text == "" {
		return nil, true
	}
	if strings.HasPrefix(text, "[") {
		var items []string
		if json.Unmarshal([]byte(text), &items) == nil {
			return items, true
		}
		return nil, false
	}
	return strings.Split(text, ","), true
}

func (r *Registry) parseLine(line string) {
	if line == "" {
		return
	}
	parts := strings.SplitN(line, ":", 2)
	if len(parts) != 2 {
		return
	}

	left := strings.TrimSpace(parts[0])
	right := strings.TrimSpace(parts[1])
	if len(left) < 3 || left[1] != '_' {
		return
	}

	typ := left[0]
	name := left[2:]

	items, ok := decodeParts(right)
	if !ok || (typ == 'H' && len(items)%2 != 0) {
		return
	}
	e := r.GetOrCreate(name, typ)
	if e == nil {
		return
	}
	restoreValues(e, items)
}

func entryValues(e *Entry) []string {
	var parts []string
	switch e.Type {
	case 'M':
		parts = append(parts, e.Arr.data...)
	case 'F':
		for cur := e.Fwd.Head; cur != nil; cur = cur.Next {
			parts = append(parts, cur.Data)
		}
	case 'L':
		for cur := e.Dbl.Head; cur != nil; cur = cur.Next {
			parts = append(parts, cur.Data)
		}
	case 'S':
		parts = append(parts, e.Stk.data...)
	case 'Q':
		parts = append(parts, e.Que.data...)
	case 'H':
		for _, item := range e.Hash.table {
			if item.state == 1 {
				parts = append(parts, item.key, item.value)
			}
		}
	}
	return parts
}

func restoreValues(e *Entry, items []string) {
	if e.Type == 'H' {
		for i := 0; i < len(items); i += 2 {
			e.Hash.Insert(items[i], items[i+1])
		}
		return
	}
	for _, val := range items {
		switch e.Type {
		case 'M':
			e.Arr.Push(val)
		case 'F':
			e.Fwd.Push(val)
		case 'L':
			e.Dbl.Push(val)
		case 'S':
			e.Stk.Push(val)
		case 'Q':
			e.Que.Push(val)
		}
	}
}

func (r *Registry) PrintAll() {
	for _, e := range r.entries {
		fmt.Printf("%c_%s : ", e.Type, e.Name)
		switch e.Type {
		case 'M':
			e.Arr.Print()
		case 'F':
			e.Fwd.Print()
		case 'L':
			e.Dbl.Print()
		case 'S':
			e.Stk.Print()
		case 'Q':
			e.Que.Print()
		case 'H':
			printHash(e.Hash)
		}
	}
}

func printHash(h *HashTable) {
	for _, item := range h.table {
		if item.state == 1 {
			fmt.Printf("%s=%s ", item.key, item.value)
		}
	}
	fmt.Println()
}
