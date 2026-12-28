package main

import (
	"github.com/stretchr/testify/require"
	"os"
	"path/filepath"
	"strings"
	"testing"
)

func captureOutput(t *testing.T) *os.File {
	t.Helper()
	f, err := os.CreateTemp(t.TempDir(), "output")
	require.NoError(t, err)
	old := os.Stdout
	os.Stdout = f
	t.Cleanup(func() {
		os.Stdout = old
		f.Close()
	})
	return f
}

func TestTextStorage(t *testing.T) {
	output := captureOutput(t)
	r := &Registry{}
	r.GetOrCreate("a", 'M').Arr.Push("10")
	r.Find("a").Arr.Push("текст, с запятой")
	r.Find("a").Arr.Push("")
	r.Find("a").Arr.Push(" строка\n")
	r.GetOrCreate("f", 'F').Fwd.Push("f")
	r.GetOrCreate("l", 'L').Dbl.Push("l")
	s := &r.GetOrCreate("s", 'S').Stk
	s.Push("a")
	s.Push("b")
	q := &r.GetOrCreate("q", 'Q').Que
	q.Push("a")
	q.Push("b")
	h := r.GetOrCreate("h", 'H').Hash
	h.Insert("ключ", "значение")
	h.Insert("empty", "")
	h.Insert("remove", "x")
	h.Remove("remove")
	r.GetOrCreate("empty", 'M')
	require.Nil(t, r.GetOrCreate("a", 'S'))
	require.Nil(t, r.GetOrCreate("bad", 'X'))
	require.Nil(t, r.GetOrCreate("", 'M'))
	file := filepath.Join(t.TempDir(), "example.txt")
	r.Save(file)
	raw, err := os.ReadFile(file)
	require.NoError(t, err)
	require.Contains(t, string(raw), "F_f : f")
	loaded := &Registry{}
	loaded.Load(file)
	require.Len(t, loaded.entries, 7)
	require.Equal(t, r.Find("a").Arr.data, loaded.Find("a").Arr.data)
	require.Equal(t, "f", loaded.Find("f").Fwd.Head.Data)
	require.Equal(t, "l", loaded.Find("l").Dbl.Head.Data)
	require.Equal(t, s.data, loaded.Find("s").Stk.data)
	require.Equal(t, q.data, loaded.Find("q").Que.data)
	require.Equal(t, "значение", loaded.Find("h").Hash.Get("ключ"))
	require.True(t, loaded.Find("h").Hash.Search("empty"))
	require.False(t, loaded.Find("h").Hash.Search("remove"))
	require.Empty(t, loaded.Find("empty").Arr.data)
	loaded.Load(file)
	require.Len(t, loaded.entries, 7)
	loaded.PrintAll()
	loaded.Load(file + ".missing")
	r.Save(filepath.Join(file, "bad"))
	for _, line := range []string{"", "bad", "x: bad", "H_bad : lone", "M_bad : [not-json", "X_bad : 1"} {
		loaded.parseLine(line)
	}
	require.Nil(t, loaded.Find("bad"))
	log, err := os.ReadFile(output.Name())
	require.NoError(t, err)
	require.Contains(t, string(log), "ERROR: cannot save file")
}

func TestCommands(t *testing.T) {
	out := captureOutput(t)
	r := &Registry{}
	commands := []string{
		"MPUSH m a", "MPUSHAT m 0 b", "MSET m 1 c", "MGET m 0", "MGET m 99", "MLEN m", "MPRINT m", "MDEL m 1",
		"FPUSH f a", "FADDH f b", "FINSA f b x", "FINSB f a y", "FGET f x", "FLEN f", "FPRINT f", "FDELBEFORE f x", "FDELAFTER f x", "FDEL f x", "FDELH f", "FDELT f",
		"LPUSH l a", "LADDH l b", "LINSA l b x", "LINSB l a y", "LGET l x", "LLEN l", "LPRINT l", "LPRINTB l", "LDELBEFORE l x", "LDELAFTER l x", "LDEL l x", "LDELH l", "LDELT l",
		"SPUSH s a", "SPUSH s b", "SPEEK s", "SLEN s", "SPRINT s", "SPOP s",
		"QPUSH q a", "QPUSH q b", "QPEEK q", "QLEN q", "QPRINT q", "QPOP q",
		"HPUT h a b", "HGET h a", "HLEN h", "HPRINT h", "HDEL h a", "HPUT h k v",
		"PRINT", "HELP", "INVALID", "MPUSH h a",
		"SPUSH empty x", "SPOP empty", "SPEEK empty", "QPUSH emptyQ x", "QPOP emptyQ", "QPEEK emptyQ",
	}
	for _, cmd := range commands {
		processCommand(strings.Fields(cmd), r)
	}
	require.False(t, processCommand(nil, r))
	require.Equal(t, []string{"b"}, r.Find("m").Arr.data)
	require.Equal(t, "v", r.Find("h").Hash.Get("k"))
	require.Equal(t, []string{"a"}, r.Find("s").Stk.data)
	require.Equal(t, []string{"b"}, r.Find("q").Que.data)
	require.Contains(t, r.Find("h").Hash.Get("k"), "v")
	text, err := os.ReadFile(out.Name())
	require.NoError(t, err)
	require.Contains(t, string(text), "Value: b")
	require.Contains(t, string(text), "ERROR: unknown command")
	require.Contains(t, string(text), "ERROR: index out of range")
}

func TestMain(t *testing.T) {
	quiet(t)
	oldArgs, oldIn := os.Args, os.Stdin
	t.Cleanup(func() { os.Args, os.Stdin = oldArgs, oldIn })
	file := filepath.Join(t.TempDir(), "data.txt")
	os.Args = []string{"app", "--file", file, "--query", "MPUSH a 10"}
	main()
	os.Args = []string{"app", "--file", file, "--query", "MPRINT a"}
	main()
	os.Args = []string{"app", "--file", file, "--query", "  "}
	main()
	stdin := filepath.Join(t.TempDir(), "stdin.txt")
	require.NoError(t, os.WriteFile(stdin, []byte("\n   \nMPUSH a 20\nPRINT\nEXIT\n"), 0600))
	in, err := os.Open(stdin)
	require.NoError(t, err)
	defer in.Close()
	os.Stdin = in
	os.Args = []string{"app", "--file", file}
	main()
	// EOF
	main()
	r := &Registry{}
	r.Load(file)
	require.Equal(t, []string{"10", "20"}, r.Find("a").Arr.data)
}
