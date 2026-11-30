# Interpreter języka stosowego (C++)

Prosty interpreter języka ezoterycznego / stosowego oparty na stosie jednokierunkowych list znaków (`stos` -> `element`). Program wczytuje jedną linię instrukcji (do 20 000 znaków) ze standardowego wejścia i wykonuje je krok po kroku.

## Struktura danych

* **`element`** – pojedynczy węzeł listy przechowujący znak (`char value`) oraz wskaźnik na kolejny element (`next`).
* **`stos`** – pojedynczy element stosu przechowujący wskaźnik na listę (`lista`) oraz wskaźnik na niższy poziom stosu (`next`).

> **Uwaga:** Funkcja `Add_el_to_list` dodaje nowe znaki **na początek listy** (jak stos), przez co napisy i liczby w listach mają często odwrotną kolejność względem standardowego zapisu (np. wpisanie `.` i `a`, potem `.` i `b` utworzy listę `b -> a`).

## Instrukcje

### Operacje na stosie i listach
* `'` – dodaje pustą listę na szczyt stosu (`Add_Empty_List`).
* `,` – zdejmuje wierzchołek stosu (`Delate_List`).
* `:` – duplikuje listę ze szczytu stosu i odkłada kopię na stos (`dwukropek`).
* `;` – zamienia miejscami dwa górne elementy stosu (`Switch_Top`).
* `@` – pobiera liczbę `A` ze szczytu stosu, zdejmuje ją, znajduje `A`-ty element stosu (od `0`) i kopiuje jego listę na szczyt (`malpa`).
* `#` – dopisuje listę ze szczytu do listy pod nim i usuwa szczyt (`hashtag`).
* `$` – odczytuje pierwszy znak listy, usuwa go z niej i odkłada jako nową, jednoelementową listę na szczyt (`split`).
* `&` – wypisuje zawartość całego stosu wraz z głębokością (`Print_Stos_exe`).

### Wejście / wyjście i konwersje
* `.` – wczytuje jeden znak ze `cin` i dodaje go do bieżącej listy na szczycie stosu.
* `>` – wypisuje pierwszy znak listy ze szczytu stosu i usuwa ten element stosu (`Print_char_and_remove`).
* `[` – zamienia pierwszy znak listy na jego kod ASCII (w postaci listy cyfr).
* `]` – traktuje listę jako liczbę (0–127) i zamienia na odpowiadający znak ASCII.
* `~` – odkłada na stos aktualny indeks instrukcji (`index`) jako listę cyfr.

### Arytmetyka, logika i sterowanie przepływem
* `+` – dodaje dwie listy traktowane jako liczby całkowite (z obsługą znaku `-`) i odkłada wynik (`suma`).
* `-` – przełącza znak minus na końcu listy (`NNegation`).
* `^` – usuwa znak minus na końcu listy (wartość bezwzględna, `Abs`).
* `!` – negacja logiczna: zamienia pojedyncze `'0'` na `'1'`, a resztę na `'0'` (`logic_negation`).
* `=` – porównuje dwie górne listy jako liczby (`1` – równe, `0` – różne).
* `<` – sprawdza, czy liczba z listy pod szczytem jest większa od liczby ze szczytu (`bigger` – `1` lub `0`).
* `?` – skok warunkowy: jeśli lista pod szczytem jest niepusta i jej pierwszy znak to nie `'0'`, ustawia `index = T - 1`, gdzie `T` to liczba ze szczytu stosu (`skok_w_krok`).
* **Inne znaki** – jeśli stos jest pusty, tworzy nową listę i dopisuje znak; w przeciwnym razie dopisuje znak do listy na szczycie.

## Kompilacja i uruchomienie

```bash
g++ -std=c++17 -Wall -Wextra main.cpp -o interpreter
./interpreter
