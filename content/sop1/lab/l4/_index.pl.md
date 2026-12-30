---
title: "L4 - Synchronizacja 1 - semafor i rwlock"
weight: 50
---

# L4 - Synchronizacja 1 - semafor i rwlock

## The alarm - semafory

Napisz wielowątkowy program zegara. Użytkownik wprowadza liczbę sekund, które program ma odmierzyć, a następnie oczekuje na odpowiedź. Program uruchamia osobny wątek dla każdego nowego żądania. Wątek usypia się na określony czas i wypisuje komunikat "Wake up". Następnie wątek kończy działanie.

Program ma ograniczenie 5 równoczesnych wątków. Jeśli program otrzyma więcej żądań, natychmiastowo wyświetli komunikat "Only 5 alarms can be set at the time".
Wpisanie `quit` (lub EOF) powoduje zaczekanie na zakończenie wszystkich aktywnych zegarów i zakończenie programu.

Ograniczenie na współbieżne wątki może być narzucone za pomocą semafora POSIX.

<em>rozwiązanie <b>l4-1.c</b>:</em>
{{< includecode "l4-1.c" >}}

Warto samemu dokonać dokładnej analizy powyższego kodu pod kątem elementów nie omawianych tutaj, proszę to zrobić jako ćwiczenie.

Czemu przed uruchomieniem wątku w serwerze alokujemy pamięć? Czy można się tej alokacji pozbyć z kodu?
{{< answer  >}} Nie możemy użyć jednej wspólnej struktury bo na raz może być więcej niż jeden wątek roboczy. Można zrobić tablice `FS_NUM` struktur ale  trzeba by wtedy zarządzać wolnymi polami w tej tablicy a to oznacza trochę więcej kodu. Najłatwiej jest zaalokować pamięć dla tej struktury przed uruchomieniem wątku. Pamiętamy o zwolnieniu tej pamięci w wątku zanim się skończy. {{< /answer >}}

Gdzie jest odliczany czas?
{{< answer  >}} W wątku roboczym, w tym celu go tworzymy. {{< /answer >}}

Czemu służy semafor?
{{< answer  >}} Semafor odlicza ile jeszcze wątków można utworzyć aby na raz nie działało ich więcej niż `FS_NUM` (5). Na początek jego wartość to 5, przed utworzeniem kolejnego wątku zmniejszamy wartość semafora. Zanim wątek skończy zwiększa tą wartość. Jeśli wartość semafora jest zerowa to nie da się już utworzyć kolejnego wątku. {{< /answer >}}

Czemu przed utworzeniem kolejnego wątku roboczego w programie używamy `sem_trywait`? Co się stanie gdy zamienimy to na `sem_wait`?
{{< answer  >}} Robimy tak, aby od razu zorientować się, że wyczerpaliśmy limit wątków. Gdyby zastąpić `sem_trywait` zwykłym `sem_wait` to program poczekałby aż się zwolni jakiś wątek i dopiero wtedy obsłużyłby zadanie, ale to oznacza, że czas odliczony dla tego zadania byłby dłuższy niż użytkownik żądał! {{< /answer >}}

Co powoduje limitowanie ustawionych alarmów do 5 naraz?
{{< answer  >}} Semafor, zerknij na 2 powyższe pytania i odpowiedzi. {{< /answer >}}


## Tablica klucz-wartość - zamek czytelnik-pisarz (`rwlock`)

Napisz wielowątkowy program prostej bazy danych klucz-wartość (10 pól całkowitoliczbowych indeksowanych `0..9`), przyjmujący jeden argument wywołania: liczbę operacji, po których program kończy działanie. Program czyta ze standardowego wejścia następujące komendy:
- `get <0-9>` — uruchamia wątek czytelnika, który usypia się na 2 sekundy podczas odczytu `table[key]`, a następnie wypisuje odczytaną wartość.
- `set <0-9> <value>` — uruchamia wątek pisarza, który usypia się na 2 sekundy podczas aktualizacji `table[key] = value`, a następnie wypisuje potwierdzenie.
- `quit` (lub EOF) — program przestaje przyjmować nowe polecenia, czeka na zakończenie wszystkich aktywnych wątków i kończy program.

Wiele żądań `get` powinno wykonywać się współbieżnie, natomiast `set` wymaga wyłącznego dostępu: żaden czytelnik ani inny pisarz nie może korzystać z tablicy, dopóki pisarz trzyma zamek.

Synchronizację można zrealizować za pomocą zamka czytelnik-pisarz POSIX (`pthread_rwlock_t`).

<em>rozwiązanie <b>l4-2.c</b>:</em>
{{< includecode "l4-2.c" >}}

Spróbuj wpisać kilka poleceń `get` jedno po drugim, a następnie przeplatać `set` z `get`, aby zaobserwować, jak wątki czytelników i pisarzy wykonują się równocześnie lub wzajemnie blokują.

Dlaczego używamy tutaj `pthread_rwlock_t` zamiast `pthread_mutex_t`?
{{< answer >}} Muteks dopuszcza w danej chwili tylko jeden wątek, więc współbieżne wywołania `get` wykonałyby się jedno po drugim (zajmując `N * 2` sekundy dla `N` odczytów). Dzięki `pthread_rwlock_rdlock` dowolna liczba czytelników może trzymać zamek jednocześnie i zakończyć odczyt razem w ok. 2 sekundy, podczas gdy `pthread_rwlock_wrlock` nadal zapewnia pisarzom wyłączny dostęp. {{< /answer >}}

Co się stanie, jeśli `writer_func` użyje `pthread_rwlock_rdlock` zamiast `pthread_rwlock_wrlock`?
{{< answer >}} Wielu pisarzy (oraz czytelników) mogłoby jednocześnie modyfikować i odczytywać `store->table[key]`, co prowadziłoby do wyścigu danych (utraconych zapisów albo odczytu nieaktualnych/niespójnych wartości). {{< /answer >}}

Dlaczego `do_work` wywołuje `pthread_join` na wszystkich utworzonych wątkach przed `pthread_rwlock_destroy`?
{{< answer >}} `pthread_join` gwarantuje, że wszystkie wątki czytelników i pisarzy zakończą pracę zanim `store` przestanie istnieć i zanim zamek zostanie zniszczony przez `pthread_rwlock_destroy(&store.rwlock)`. Niszczenie zamka, który jest nadal zajęty lub na który czekają wątki, jest zachowaniem niezdefiniowanym. {{< /answer >}}

Jaki problem może wystąpić, jeśli żądania `get` napływają ciągle, podczas gdy wątek `set` czeka na zamek?
{{< answer >}} W zależności od implementacji i atrybutów zamka nakładający się na siebie czytelnicy mogą zagłodzić czekających pisarzy (zagłodzenie pisarzy), lub odwrotnie, jeśli preferowani są pisarze. Na Linuksie można zmienić to zachowanie niestandardowym atrybutem `pthread_rwlockattr_setkind_np` albo użyć nieblokujących funkcji `pthread_rwlock_tryrdlock` / `pthread_rwlock_trywrlock`. {{< /answer >}}

Wykonaj przykładowe zadania. Podczas laboratorium będziesz miał więcej czasu oraz dostępny startowy kod, jeśli jednak wykonasz poniższe zadania w przewidzianym czasie, to znaczy, że jesteś dobrze przygotowany do zajęć.

- [Zadanie 1]({{< ref "/sop1/lab/l4/example1" >}}) (etapy 1-3, 4-5 na L5) ~90 minut


## Kody źródłowe z treści tutoriala

{{% codeattachments %}}