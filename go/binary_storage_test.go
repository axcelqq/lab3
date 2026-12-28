package main

import (
	"bytes"
	"os"
	"path/filepath"
	"strings"
	"testing"

	"github.com/stretchr/testify/require"
)

func TestBinaryStorage(t *testing.T) {
	quiet(t)
	r := &Registry{}
	fwd := &r.GetOrCreate("f1", 'F').Fwd
	fwd.Push("Apple")
	fwd.Push("Orange")
	fwd.Push("строка, с запятой")
	fwd.Push("")
	dbl := &r.GetOrCreate("l1", 'L').Dbl
	dbl.Push("10")
	dbl.Push("20")
	dbl.Push("30")
	r.GetOrCreate("empty", 'F')
	r.GetOrCreate("m", 'M').Arr.Push("a")
	s := &r.GetOrCreate("s", 'S').Stk
	s.Push("b")
	s.Push("top")
	q := &r.GetOrCreate("q", 'Q').Que
	q.Push("c")
	q.Push("next")
	h := r.GetOrCreate("h", 'H').Hash
	h.Insert("ключ", "значение")
	h.Insert("key2", "val2")

	file := filepath.Join(t.TempDir(), "lists.bin")
	r.Save(file)
	raw, err := os.ReadFile(file)
	require.NoError(t, err)
	require.Equal(t, binaryMagic, string(raw[:4]))
	require.Contains(t, raw, byte(0))

	restored := &Registry{}
	require.NoError(t, restored.Load(file))
	require.Len(t, restored.entries, len(r.entries))
	for _, e := range r.entries {
		actual := restored.Find(e.Name)
		require.NotNil(t, actual)
		require.Equal(t, e.Type, actual.Type)
		if e.Type == 'H' {
			require.Equal(t, e.Hash.Size(), actual.Hash.Size())
			for _, item := range e.Hash.table {
				if item.state == 1 {
					require.True(t, actual.Hash.Search(item.key))
					require.Equal(t, item.value, actual.Hash.Get(item.key))
				}
			}
		} else {
			require.Equal(t, entryValues(e), entryValues(actual))
		}
	}
	f := &restored.Find("f1").Fwd
	require.Equal(t, 4, f.Size)
	require.Equal(t, "Apple", f.Head.Data)
	require.Equal(t, "", f.Tail.Data)
	require.Nil(t, f.Tail.Next)
	l := &restored.Find("l1").Dbl
	require.Equal(t, 3, l.Size)
	require.Equal(t, "30", l.Tail.Data)
	require.Equal(t, "20", l.Tail.Prev.Data)
	require.Equal(t, l.Tail, l.Tail.Prev.Next)
	require.Nil(t, l.Head.Prev)
	require.Equal(t, "значение", restored.Find("h").Hash.Get("ключ"))

	// После загрузки список остаётся рабочим.
	l.RemoveTail()
	f.Push("new")
	restored.Save(file)
	require.NoError(t, r.Load(file))
	require.Equal(t, "new", r.Find("f1").Fwd.Tail.Data)
	require.Equal(t, "20", r.Find("l1").Dbl.Tail.Data)
}

func TestBinaryErrors(t *testing.T) {
	quiet(t)
	r := &Registry{}
	r.GetOrCreate("keep", 'F').Fwd.Push("x")
	dir := t.TempDir()
	file := filepath.Join(dir, "bad.bin")
	require.Error(t, r.LoadBinary(file))
	require.NoError(t, r.Load(file)) // первый запуск: файла пока нет
	require.Error(t, r.SaveBinary(dir))
	r.Save(filepath.Join(file, "bad.bin"))
	var out bytes.Buffer
	require.Error(t, writeNumber(&out, -1))
	require.Error(t, writeNumber(&out, binaryLimit+1))
	require.Error(t, writeString(&out, strings.Repeat("x", binaryLimit+1)))
	require.NoError(t, writeNumber(&out, 2))
	out.WriteByte('a')
	_, err := readString(bytes.NewReader(out.Bytes()))
	require.Error(t, err)
	_, err = readNumber(bytes.NewReader([]byte{255, 255, 255, 255}))
	require.Error(t, err)

	// Повреждённые файлы не должны менять текущий реестр.
	valid := filepath.Join(dir, "good.bin")
	require.NoError(t, r.SaveBinary(valid))
	raw, err := os.ReadFile(valid)
	require.NoError(t, err)
	for i := 0; i < len(raw); i++ {
		require.NoError(t, os.WriteFile(file, raw[:i], 0600))
		require.Error(t, r.LoadBinary(file))
		require.Equal(t, "x", r.Find("keep").Fwd.Head.Data)
	}
	require.NoError(t, os.WriteFile(file, append(raw, 0), 0600))
	require.Error(t, r.Load(file))
	badType := append([]byte(nil), raw...)
	badType[8] = 'X'
	require.NoError(t, os.WriteFile(file, badType, 0600))
	require.Error(t, r.LoadBinary(file))

	// Одинаковое имя или нечётное число строк у хеш-таблицы.
	var b bytes.Buffer
	b.WriteString(binaryMagic)
	require.NoError(t, writeNumber(&b, 2))
	for i := 0; i < 2; i++ {
		b.WriteByte('F')
		require.NoError(t, writeString(&b, "same"))
		require.NoError(t, writeNumber(&b, 0))
	}
	require.NoError(t, os.WriteFile(file, b.Bytes(), 0600))
	require.Error(t, r.LoadBinary(file))
	b.Reset()
	b.WriteString(binaryMagic)
	require.NoError(t, writeNumber(&b, 1))
	b.WriteByte('H')
	require.NoError(t, writeString(&b, "h"))
	require.NoError(t, writeNumber(&b, 1))
	require.NoError(t, writeString(&b, "key"))
	require.NoError(t, os.WriteFile(file, b.Bytes(), 0600))
	require.Error(t, r.LoadBinary(file))
}

func TestBinaryOldList(t *testing.T) {
	// Пример файла, созданного предыдущей версией GSL1.
	var b bytes.Buffer
	b.WriteString(oldListMagic)
	require.NoError(t, writeNumber(&b, 1))
	require.NoError(t, writeString(&b, "f1"))
	require.NoError(t, writeNumber(&b, 2))
	require.NoError(t, writeString(&b, "Apple"))
	require.NoError(t, writeString(&b, "Orange"))
	file := filepath.Join(t.TempDir(), "list.bin")
	require.NoError(t, os.WriteFile(file, b.Bytes(), 0600))
	r := &Registry{}
	require.NoError(t, r.Load(file))
	require.Equal(t, []string{"Apple", "Orange"}, entryValues(r.Find("f1")))

	// При следующем сохранении добавляется новый формат и новые структуры.
	r.GetOrCreate("m1", 'M').Arr.Push("10")
	require.NoError(t, r.SaveBinary(file))
	raw, err := os.ReadFile(file)
	require.NoError(t, err)
	require.True(t, bytes.HasPrefix(raw, []byte(binaryMagic)))
	require.NoError(t, r.Load(file))
	require.Equal(t, []string{"Apple", "Orange"}, entryValues(r.Find("f1")))
	require.Equal(t, []string{"10"}, entryValues(r.Find("m1")))
}
