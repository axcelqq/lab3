package main

import (
	"github.com/stretchr/testify/require"
	"strconv"
	"testing"
)

// Перенаправление вывода команд, чтобы ожидаемые ошибки не засоряли тесты.
func quiet(t *testing.T) {
	t.Helper()
	captureOutput(t)
}

func TestArray(t *testing.T) {
	quiet(t)
	a := &Array{}
	a.RemoveAt(0)
	a.Push("a")
	a.Push("c")
	a.PushAt(1, "b")
	a.PushAt(-1, "x")
	a.PushAt(99, "x")
	require.Equal(t, []string{"a", "b", "c"}, a.data)
	v, ok := a.Get(1)
	require.True(t, ok)
	require.Equal(t, "b", v)
	_, ok = a.Get(-1)
	require.False(t, ok)
	a.Set(1, "d")
	a.Set(99, "x")
	a.RemoveAt(-1)
	a.RemoveAt(0)
	require.Equal(t, []string{"d", "c"}, a.data)
	a.Print()
}

type testList interface {
	Push(string)
	AddHead(string)
	InsertAfterValue(string, string)
	InsertBeforeValue(string, string)
	RemoveHead()
	RemoveTail()
	RemoveValue(string)
	RemoveBeforeValue(string)
	RemoveAfterValue(string)
	Search(string) int
	Print()
}

func exerciseList(t *testing.T, l testList) {
	l.RemoveHead()
	l.RemoveTail()
	l.RemoveValue("missing")
	l.RemoveBeforeValue("missing")
	l.RemoveAfterValue("missing")
	l.InsertBeforeValue("missing", "x")
	l.InsertAfterValue("missing", "x")
	require.Equal(t, -1, l.Search("missing"))
	l.AddHead("b")
	l.AddHead("a")
	l.Push("d")
	l.InsertAfterValue("b", "c")
	l.InsertAfterValue("d", "e")
	l.InsertBeforeValue("a", "z")
	l.InsertBeforeValue("d", "x")
	l.InsertBeforeValue("missing", "x")
	l.InsertAfterValue("missing", "x")
	require.Equal(t, 0, l.Search("z"))
	require.Equal(t, 6, l.Search("e"))
	l.RemoveBeforeValue("a") // z
	l.RemoveBeforeValue("d") // x
	l.RemoveBeforeValue("a") // перед головой нет узла
	l.RemoveAfterValue("a")  // b
	l.RemoveAfterValue("d")  // e, хвост
	l.RemoveAfterValue("d")  // уже хвост
	l.RemoveValue("c")
	l.RemoveValue("missing")
	require.Equal(t, 1, l.Search("d"))
	l.Print()
	l.RemoveValue("d") // хвост
	l.RemoveValue("a") // голова
	require.Equal(t, -1, l.Search("a"))
	l.Push("a")
	l.RemoveTail() // единственный узел
	l.Push("a")
	l.Push("b")
	l.Push("c")
	l.RemoveTail()
	l.RemoveHead()
	l.RemoveHead()
	require.Equal(t, -1, l.Search("b"))
}

func TestSList(t *testing.T) {
	quiet(t)
	l := &SList{}
	exerciseList(t, l)
	require.Zero(t, l.Size)
	require.Nil(t, l.Head)
	require.Nil(t, l.Tail)
}

func TestDList(t *testing.T) {
	quiet(t)
	l := &DList{}
	exerciseList(t, l)
	require.Zero(t, l.Size)
	require.Nil(t, l.Head)
	require.Nil(t, l.Tail)
	l.Push("a")
	l.Push("b")
	l.PrintBackward()
	require.Equal(t, l.Head, l.Tail.Prev)
}

func TestStackQueue(t *testing.T) {
	quiet(t)
	s, q := &Stack{}, &Queue{}
	s.Pop()
	q.Pop()
	_, ok := s.Peek()
	require.False(t, ok)
	_, ok = q.Peek()
	require.False(t, ok)
	s.Push("a")
	s.Push("b")
	q.Push("a")
	q.Push("b")
	v, ok := s.Peek()
	require.True(t, ok)
	require.Equal(t, "b", v)
	v, ok = q.Peek()
	require.True(t, ok)
	require.Equal(t, "a", v)
	s.Print()
	q.Print()
	s.Pop()
	q.Pop()
	require.Equal(t, []string{"a"}, s.data)
	require.Equal(t, []string{"b"}, q.data)
	s.Pop()
	q.Pop()
	require.Empty(t, s.data)
	require.Empty(t, q.data)
}

func equal(t *testing.T, got, want any) {
	t.Helper()
	require.Equal(t, want, got)
}

func TestHash(t *testing.T) {
	for _, method := range []int{1, 2} {
		h := NewHashTable(0, method)
		h.Insert("a", "1")
		h.Insert("b", "2")
		h.Insert("c", "3")
		h.Insert("b", "new")
		equal(t, h.Size(), 3)
		equal(t, h.Get("b"), "new")
		equal(t, h.Search("a"), true)
		h.Remove("a")
		h.Remove("missing")
		equal(t, h.Search("a"), false)
		equal(t, h.Get("missing"), "")
		equal(t, h.Size(), 2)
		for i := 0; i < 100; i++ {
			h.Insert(strconv.Itoa(i), "v")
		}
		for i := 0; i < 100; i++ {
			equal(t, h.Get(strconv.Itoa(i)), "v")
		}
		if h.Collisions() == 0 {
			t.Fatal("expected collisions")
		}
	}
	h := NewHashTable(11, 1)
	h.Insert("a", "1")
	h.Insert("l", "2")
	h.Remove("a")
	h.Insert("l", "new")
	equal(t, h.Size(), 1)
	equal(t, h.Get("l"), "new")
}

func BenchmarkArray(b *testing.B) {
	a := &Array{}
	for i := 0; i < b.N; i++ {
		a.Push("x")
		a.RemoveAt(0)
	}
}
func BenchmarkSList(b *testing.B) {
	l := &SList{}
	for i := 0; i < b.N; i++ {
		l.AddHead("x")
		l.RemoveHead()
	}
}
func BenchmarkDList(b *testing.B) {
	l := &DList{}
	for i := 0; i < b.N; i++ {
		l.AddHead("x")
		l.RemoveHead()
	}
}
func BenchmarkStack(b *testing.B) {
	s := &Stack{}
	for i := 0; i < b.N; i++ {
		s.Push("x")
		s.Pop()
	}
}
func BenchmarkQueue(b *testing.B) {
	q := &Queue{}
	for i := 0; i < b.N; i++ {
		q.Push("x")
		q.Pop()
	}
}
func BenchmarkHash(b *testing.B) {
	h := NewHashTable(11, 1)
	for i := 0; i < b.N; i++ {
		h.Insert("x", "v")
		h.Remove("x")
	}
}
