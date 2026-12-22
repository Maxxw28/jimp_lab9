CC = gcc
CFLAGS = -Wall --pedantic

all:
	mkdir -p bin
	$(CC) $(CFLAGS) src/*.c -o bin/gauss

# Uruchamia przyklad z zadania, a potem wszystkie zestawy z dane/testy/*/
# Kazdy zestaw to katalog z plikami: A, b oraz wynik.txt (oczekiwany wydruk).
test: all
	@echo "=== Przyklad z zadania (dane/A, dane/b) ==="
	bin/gauss dane/A dane/b
	@echo ""
	@echo "=== Testy automatyczne (dane/testy) ==="
	@pass=0; fail=0; \
	for d in dane/testy/*/; do \
		name=$$(basename $$d); \
		out=$$(bin/gauss $${d}A $${d}b 2>&1 | tr -d '\r'); \
		exp=$$(tr -d '\r' < $${d}wynik.txt); \
		if [ "$$out" = "$$exp" ]; then \
			echo "[ OK ]  $$name"; pass=$$((pass+1)); \
		else \
			echo "[FAIL]  $$name"; fail=$$((fail+1)); \
		fi; \
	done; \
	echo "Zaliczone: $$pass, niezaliczone: $$fail"; \
	[ $$fail -eq 0 ]

.PHONY: all test
