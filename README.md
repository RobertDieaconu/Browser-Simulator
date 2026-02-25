# Browser Simulator — Tema 1

**Autor:** Dieaconu Robert Cristian — 324 CD

## Descriere

Simularea unui browser web în limbajul C. Programul gestionează tab-uri și istoricul de navigare al fiecărui tab, procesând comenzi citite de la `stdin`.

## Structuri de date utilizate

### Liste dublu înlănțuite (cu santinelă) — tab-uri
Tab-urile browserului sunt stocate într-o listă dublu înlănțuită circulară cu nod santinelă (`tab_list`). Santinela are `id = -1`, iar tab-ul implicit (vid) are `id = 0`. Această structură permite navigarea ciclică între tab-uri (`NEXT`, `PREV`).

### Stive — istoricul paginilor
Fiecare tab conține două stive:
- `backwards_stack` — pagini vizitate anterior (pentru `BACKWARD`)
- `forwards_stack` — pagini anulate (pentru `FORWARD`)

## Structura proiectului

```
.
├── Makefile
├── include/
│   ├── browser.h   # Structuri: browser, tab_list, tab_node
│   ├── tab.h       # Structuri: tab, stack, stack_node
│   └── page.h      # Structura: page (id, url, descriere)
└── src/
    ├── main.c      # Citirea input-ului si executia comenzilor
    ├── browser.c   # Logica browserului si gestionarea tab-urilor
    ├── tab.c       # Logica tab-urilor, stivelor si navigarii
    └── page.c      # Crearea paginilor
```

## Compilare

```bash
make
```

Se generează executabilul `tema1`.

```bash
make clean   # sterge obiectele si executabilul
```

## Formatul input-ului

```
<nr_pagini>
<id_pagina>
<url>
<descriere>
...
<nr_operatii>
<OPERATIE> [argument]
...
```

### Comenzi suportate

| Comandă | Argument | Descriere |
|---|---|---|
| `NEW_TAB` | — | Creează un tab nou și îl face activ |
| `CLOSE` | — | Închide tab-ul curent |
| `OPEN` | `<id>` | Comută la tab-ul cu id-ul specificat |
| `NEXT` | — | Trece la tab-ul următor (circular) |
| `PREV` | — | Trece la tab-ul anterior (circular) |
| `PAGE` | `<id>` | Deschide pagina cu id-ul dat în tab-ul activ |
| `BACKWARD` | — | Navighează înapoi în istoricul tab-ului activ |
| `FORWARD` | — | Navighează înainte în istoricul tab-ului activ |
| `PRINT` | — | Afișează id-urile tab-urilor (începând de la cel activ) și descrierea paginii curente |
| `PRINT_HISTORY` | `<id>` | Afișează istoricul complet de navigare al tab-ului cu id-ul dat |

### Erori

Operațiile invalide (tab inexistent, stivă goală, închiderea tab-ului 0) afișează:
```
403 Forbidden
```

## Exemplu de rulare

```bash
./tema1 < input.txt
```

### Input exemplu

```
2
1
https://google.com
Google Search
2
https://acs.pub.ro/
Computer Science
5
NEW_TAB
PAGE 1
NEW_TAB
PAGE 2
PRINT
```

### Output exemplu

```
2 1 
Computer Science
```

## Pagina implicită

Fiecare tab nou creat are ca pagină implicită:
- **URL:** `https://acs.pub.ro/`
- **Descriere:** `Computer Science`
