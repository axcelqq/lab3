package main

type slot struct {
	key, value string
	state      int // 0 — пустая, 1 — занята, 2 — удалена
}

// HashTable — открытая адресация: method=1 линейное, method=2 двойное хеширование.
type HashTable struct {
	table                    []slot
	size, method, collisions int
}

func nextPrime(n int) int {
	for {
		if n < 2 {
			n = 2
		}
		prime := true
		for i := 2; i <= n/i; i++ {
			if n%i == 0 {
				prime = false
				break
			}
		}
		if prime {
			return n
		}
		n++
	}
}
func NewHashTable(capacity, method int) *HashTable {
	return &HashTable{table: make([]slot, nextPrime(capacity)), method: method}
}
func (h *HashTable) position(key string, i int) int {
	var a uint64 = 5381
	var b uint64
	for _, c := range []byte(key) {
		a = a*33 + uint64(c)
		b = b*65599 + uint64(c)
	}
	n := uint64(len(h.table))
	step := uint64(1)
	if h.method != 1 {
		step = b % n
		if step == 0 {
			step = 1
		}
	}
	return int((a%n + uint64(i)*step) % n)
}
func (h *HashTable) Insert(key, value string) {
	if (h.size+1)*10 >= len(h.table)*9 {
		old := h.table
		h.table = make([]slot, nextPrime(len(old)*2))
		h.size = 0
		for _, s := range old {
			if s.state == 1 {
				h.Insert(s.key, s.value)
			}
		}
	}
	free := -1
	for i := 0; i < len(h.table); i++ {
		p := h.position(key, i)
		s := &h.table[p]
		if s.state == 1 && s.key == key {
			s.value = value
			return
		}
		if s.state != 1 && free < 0 {
			free = p
		}
		if s.state == 0 {
			break
		}
		if s.state == 1 {
			h.collisions++
		}
	}
	h.table[free] = slot{key, value, 1}
	h.size++
}
func (h *HashTable) find(key string) int {
	for i := 0; i < len(h.table); i++ {
		p := h.position(key, i)
		s := h.table[p]
		if s.state == 0 {
			break
		}
		if s.state == 1 && s.key == key {
			return p
		}
	}
	return -1
}
func (h *HashTable) Search(key string) bool { return h.find(key) >= 0 }
func (h *HashTable) Get(key string) string {
	if i := h.find(key); i >= 0 {
		return h.table[i].value
	}
	return ""
}
func (h *HashTable) Remove(key string) {
	if i := h.find(key); i >= 0 {
		h.table[i].state = 2
		h.size--
	}
}
func (h *HashTable) Size() int       { return h.size }
func (h *HashTable) Collisions() int { return h.collisions }
