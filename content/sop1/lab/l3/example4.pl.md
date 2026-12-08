---
title: "Zadanie testowe z tematu Wątki muteksy i sygnały"
date: 2022-02-05T19:36:50+01:00
bookHidden: true
---

## Treść

Jest rok 2025. W Bitronce - współczesnym imperium handlu detalicznego - wciąż panuje chaos.
W ferworze codziennej walki o bułki
pełnoziarniste, klienci sklepu wprowadzają zamęt na sklepowych półkach.
Zamieniają miejsca chipsów z jogurtami, wciskają jabłka między gruszki.
Guma do żucia? Najlepiej obok masła. Puszka ananasów? A co jeśli
wyląduje na nabiale? Najgorsza jest w tym wszystkim pani Hermina, która
codziennie przekłada baterie AA do działu z mrożonkami, bo "tu jest
chłodniej". Nie mówiąc już o paletach tarasujących alejki, w sklepie
panuje rozgardiasz.

Wieczorami, gdy ostatni klient wychodzi z torbą pełną cukierków
zważonych jako cebula, do akcji sprzątającej wkraczają pracownicy,
próbując przywrócić porządek. "Te baterie znowu przy mrożonkach!?" -
ktoś krzyknie, a echo roznosi się aż do działu z owocami. Pracownicy
wiedzą, że porządkowanie sklepu to walka z wiatrakami, ponieważ chaos
powróci wraz z pierwszym otwarciem drzwi kolejnego poranka. Ale nie
poddają się. Każdy z nich losowo wybiera parę produktów z półek i
podejmuje decyzję, czy ich miejsce wymaga zmiany. Jeśli tak, produkty
wędrują na właściwe (a przynajmniej bardziej logiczne) miejsca.

Twoim zadaniem jest napisanie symulacji działania sklepu, w której w
ciągu dnia trwa nieustanny chaos, a nocą pracownicy usiłują uporządkować
sklepowe półki, przynajmniej na chwilę. Symulacja ma być zrealizowana z
wykorzystaniem wątków oraz sygnałów.

**Niedozwolone jest korzystanie ze zmiennych globalnych, ani
statycznych.**

Etapy:

1. Program przyjmuje dwa parametry: `8 ≤ N ≤ 256` - liczbę produktów
oraz `1 ≤ M ≤ 16` - liczbę pracowników. Uruchom *M* wątków
pracowników. Każdy pracownik wypisuje
`Worker <index>: Reporting for the night shift!` i kończy się. Główny
wątek czeka na zakończenie się wszystkich wątków. 

2. Sklep reprezentowany
jest jako tablica jednowymiarowa o rozmiarze *N*, gdzie każdy indeks
tablicy oznacza jedną półkę, a wartość w nim to aktualny produkt (liczba
całkowita od *1* do *N*). Każdy produkt chroniony jest dedykowanym
muteksem. Na początku programu przetasuj tablicę dostarczoną metodą
`shuffle`. Po zameldowaniu się, każdy pracownik 10 razy losowo wybiera
dwa różne indeksy z przedziału ([1, N]) i śpi `100 ms`. Jeśli produkty
na tych indeksach są w złej kolejności (tzn. wartość w pierwszym
indeksie jest większa niż w drugim), zamienia je miejscami, aby
zwiększyć porządek na półkach, śpiąc `50 ms` podczas zamiany.

3. Pracownicy
pracują teraz aż do otrzymania sygnału `SIGINT`. Wprowadź wątek do
dedykowanej obsługi sygnałów - po otrzymaniu sygnału `SIGINT`, wątek ten
ustawia współdzieloną flagę informującą pracowników o końcu pracy.

4. Dodaj
obsługę sygnałów `SIGALRM` i `SIGUSR1`. Po otrzymaniu sygnału `SIGALRM`
wątek wypisuje obecny stan półek sklepowych i ustawia kolejny alarm za
następną sekundę. Pierwszy alarm na sekundę ustawia wątek czekający na
sygnały. Po otrzymaniu `SIGUSR1` wątek przetasowuje współdzieloną
tablicę. Pamiętaj o zablokowaniu dostępu do całej tablicy przy obydwu
operacjach.Dodaj obsługę sygnału `SIGUSR2`. Po otrzymaniu sygnału
`SIGUSR2` anulowany jest jeden losowy wątek pracownika. Po anulowaniu
wszystkich wątków pracowników program się kończy.
