---
title: "L3 - Wątki, mutexy i sygnały"
date: 2022-02-05T19:20:38+01:00
weight: 40
---

# Tutorial 3 - Wątki, mutexy i sygnały

{{< hint info >}}
Uwagi wstępne:

- Szybkie przejrzenie tutoriala prawdopodobnie nic nie pomoże, należy samodzielnie uruchomić programy, sprawdzić jak
  działają, poczytać materiały dodatkowe takie jak strony man. W trakcie czytania sugeruję wykonywać ćwiczenia a na
  koniec przykładowe zadanie.
- Na żółtych polach podaję dodatkowe informacje, niebieskie zawierają pytania i ćwiczenia. Pod pytaniami znajdują się
  odpowiedzi, które staną się widoczne dopiero po kliknięciu. Proszę najpierw spróbować sobie odpowiedzieć na pytanie
  samemu a dopiero potem sprawdzać odpowiedź.
- Pełne kody do zajęć znajdują się w załącznikach na dole strony. W tekście są tylko te linie kodu, które są konieczne
  do zrozumienia problemu.
- Materiały i ćwiczenia są ułożone w pewną logiczną całość, czasem do wykonania ćwiczenia konieczny jest stan osiągnięty
  poprzednim ćwiczeniem dlatego zalecam wykonywanie ćwiczeń w miarę przyswajania materiału.
- Większość ćwiczeń wymaga użycia konsoli poleceń, zazwyczaj zakładam, że pracujemy w jednym i tym samym katalogu
  roboczym więc wszystkie potrzebne pliki są "pod ręką" tzn. nie ma potrzeby podawania ścieżek dostępu.
- To co ćwiczymy wróci podczas kolejnych zajęć. Jeśli po zajęciach i teście coś nadal pozostaje niejasne proszę to
  poćwiczyć a jeśli trzeba dopytać się u prowadzących.
- Ten tutorial opiera się na przykładach od naszego studenta, drobne ich słabości występują jedynie w częściach nie
  związanych z wątkami i zostawiłem je celowo. Są one omawiane w komentarzach i zadaniach. To co się powtarza to:
  - Funkcje main są za długie, można je łatwo podzielić
  - Nadużywany jest typ bool, wymaga to nawet specjalnego pliku nagłówkowego, prościej i bardziej klasycznie można użyć 0
    i 1
  - Pojawiają się "magic numbers" - stałe liczbowe zamiast zdefiniowanych makr
{{< /hint >}}

## Tworzenie wątków
Wątek tworzymy używając funkcji `pthread_create`:

```
int pthread_create(pthread_t *restrict thread,
                  const pthread_attr_t *restrict attr,
                  void *(*start_routine)(void*),
                  void *restrict arg);
```

Wartość zwracana przez `pthread_create` niesie informację jedynie o poprawnym wykonaniu funkcji lub błędzie. Identyfikator nowego wątku zostaje zapisany do pierwszego argumentu.

Drugi argument pozwala wyspecyfikować atrybuty wątku - zobacz  `man 3p pthread_attr_destroy` i `man -k pthread_attr_set`. Przekazując `NULL` ustawimy domyślne wartości atrybutów.

Trzecim argumentem `pthread_create` jest wskaźnik na funkcję o sygnaturze:

```
void *function(void *args);
```

która będzie wykonywana przez nowoutworzony wątek.

Ostatni argument służy do przekazania argumentów do funkcji. Jest typu `void*`, co w C oznacza wskaźnik o nieustalonym typie - na cokolwiek. Żeby go użyć musimy zrzutować go na właściwy typ.


```
man 3p pthread_create
```

### Czekanie na zakończenie wątków

Najczęściej chcemy, żeby główny wątek poczekał na zakończenie nowoutworzonych wątków. Służy do tego funkcja `pthread_join`:

```
int pthread_join(pthread_t thread, void **value_ptr);
```

Jej wywołanie blokuje wykonanie programu do czasu aż dany wątek się zakończy.

Podobnie jak przy `pthread_create` wartość zwracana służy tu tylko do sygnalizowania błędów. Wartość zwracana przez wątek (czyli przez funkcję, którą wykonuje) zostanie zapisana do drugiego argumentu `pthread_join`.

Nie mamy tu możliwości czekania na dowolny wątek - zawsze musimy podać konkretny identyfikator wątku, na który czekamy.

```
man 3p pthread_join
```

### Zadanie

Cel:
Napisać program przybliżający wartość PI metodą Monte Carlo. Program przyjmuje dwa parametry:
- k ... liczbę wątków użytych do estymacji,
- n ... liczbę losowanych wartości przez każdy wątek.

Każdy wątek (z wyjątkiem głównego) ma przeprowadzać własną estymację. 
W momencie kiedy wszystkie wątki zakończą obliczenia, wątek główny wypisuje obliczoną wartość jako średnią z wszystkich symulacji.

Co student musi wiedzieć:
- man 7 pthreads
- man 3p pthread_create
- man 3p pthread_join
- man 3p rand (informacja o `rand_r`)
- metoda Monte-Carlo, w paragrafie "Monte Carlo methods" na <a href="https://en.wikipedia.org/wiki/Pi#Monte_Carlo_methods"> stronie.</a>

### Rozwiązanie

**Makefile**

```makefile
CC=gcc
CFLAGS=-std=gnu99 -Wall -fsanitize=address,undefined
LDFLAGS=-fsanitize=address,undefined
LDLIBS=-lpthread
```

Flaga `-lpthread` będzie nam potrzebna w całym tutorialu, biblioteka nazywa się `libpthread.so` (po `-l` podajemy nazwę z
odciętym początkowym `lib`)

**prog17.c**:
{{< includecode "prog17.c" >}}


### Uwagi i pytania

Deklaracje zapowiadające (nie definicje) funkcji mogą być bardzo użyteczne, czasem są wręcz niezbędne, jeśli nie wiesz o
czym mowa poczytaj <a href="http://en.cppreference.com/w/c/language/function_declaration"> tutaj</a>.

W programach wielowątkowych nie można poprawnie używać funkcji `rand`, zamiast tego używamy `rand_r`, jednak ta funkcja
wymaga indywidualnego ziarna dla każdego z wątków.

W tym programie wykorzystanie wątków jest bardzo proste, program główny czeka zaraz po utworzeniu na ich zakończenie,
możliwe są dużo bardziej skomplikowane scenariusze.

Pamiętaj, że niemal każde wywołanie funkcji systemowej (i wielu funkcji bibliotecznych) wymaga sprawdzenia czy nie
wystąpił błąd i odpowiedniej reakcji jeśli wystąpił.

Zamiast makra `ERR` używamy nowego `HANDLE_ERR`, czemu?
{{< answer  >}}
Funkcje operujące na wątkach (z nazwami `pthread_*` i nie tylko) nie ustawiają `errno`.
Zamiast tego zwracają kod błędu - użycie `ERR` spowodowałoby komunikaty o błędach w rodzaju `success: plik:linia` bo `errno` byłoby równe 0.
Trzeba o tym pamiętać i dobierać dobrą obsługę błędów do funkcji.
{{< /answer >}}

Jak dane są przekazywane do nowo tworzonych wątków?
{{< answer  >}} Wyłącznie przez strukturę `targs_t` do której wskaźnik jest argumentem funkcji wątku, nie ma żadnego powodu aby użyć zmiennych globalnych. {{< /answer >}}

Czy dane na których pracują wątki są współdzielone pomiędzy nimi?
{{< answer  >}} W tym programie nie, zatem nie ma też konieczności niczego synchronizować, każdy wątek dostaje tylko swoje dane. {{< /answer >}}

Skąd wątki biorą "ziarno" do swoich wywołań `rand_r`?
{{< answer  >}} Dostają to ziarno jako jedno z pól struktury z danymi wątku. {{< /answer >}}

Czemu w kodzie używamy `srand`/`rand` czy to nie przeczy uwadze podanej kilka punktów powyżej? 
{{< answer  >}} Tylko jeden wątek używa `srand`/`rand` do tego czyni to zanim wystartują inne wątki zatem na etapie gdy program jest jeszcze jednowątkowy. Problem z `srand`/`rand` polega na pojedynczej zmiennej globalnej przechowującej aktualne ziarno (zmienna ta jest ukryta w bibliotece).  {{< /answer >}}

Czy moglibyśmy mieć jedną strukturę z parametrami startowymi programu? Czemu?
{{< answer  >}} Nie, ze względu na pole z ziarnem losowości, to musi być inne dla wszystkich wątków {{< /answer >}}

Czy tablica ze strukturami startowymi mogłaby być zmienną automatyczną a nie dynamiczną? 
{{< answer  >}} Tylko jeśli dodalibyśmy istotne ograniczenie na liczbę wątków (np.: do tysiąca), w przeciwnym wypadku tablica ta może zająć cały stos.  {{< /answer >}}

Czemu służy zwalnianie pamięci danych zwróconych przez wątek?
{{< answer  >}} Pamięć na te dane została przydzielona dynamicznie, sterta jest wspólna dla wątków więc musimy zwolnić tę pamięć, zakończenie się wątku nie zrobi tego za nas. {{< /answer >}}

Czy można zwrócić z wątku adres lokalnej (dla wątku) zmiennej automatycznej z wynikiem? 
{{< answer  >}} Nie, w momencie końca wątku jego stos jest zwalniany, więc jakikolwiek wskaźnik na tę pamięć przestaje być wiarygodny. Co gorsza, w wielu przypadkach to będzie wyglądać jakby działało, bo do "zepsucia" potrzeba aby program nadpisał sobie tę pamięć. Należy być wyjątkowo wyczulonym na tego rodzaju błędy bo są one potem bardzo trudne do wyszukania! {{< /answer >}}

Czy można jakoś uniknąć dodatkowej alokacji w funkcji wątku?
{{< answer   >}} Tak, możemy dodać pole na wynik w strukturze `targs_t`. {{< /answer  >}}

## Wątki typu detached i synchronizacja mutexem

Co do zasady przy zwykłych wątkach musimy wywołać `pthread_join`. Wyjątek stanowią wątki typu "detached" (ang. _detached thread_) - czyli wątki "odłączone" od głównego. Taki typ wątków może być użyteczny, ma jednak dwie wady - skoro nie możemy na nim użyć `pthread_join` nie mamy jak poczekać na jego zakończenie oraz jak przekazać z niego dane do wątku głównego.

Wątek "detached" możemy uzyskać przez podanie odpowiednich atrybutów przy `pthread_create` albo poprzez "odłączenie" już uruchomionego wątku.

Pierwsza metoda polega na inicjalizacji obiektu typu `pthread_attr_t` używając `pthread_attr_init`. Następnie używając funkcji `pthread_attr_setdetachstate` ustawiamy `PTHREAD_CREATE_DETACHED`. Potem tworzymy wątek funkcją `pthread_create` przekazując utworzone atrybuty jako parametr. Należy pamiętać, żeby po użyciu usunąć stworzone atrybuty funkcją `pthread_attr_destroy`.

```
man 3p pthread_attr_destroy
man 3p pthread_attr_getdetachstate
man 3p pthread_create
```

Druga metoda polega na wywołaniu funkcji `pthread_detach` podając identyfikator wątku. Tym sposobem wątek może też sam się "odłączyć" - uzyskując swój identyfikator dzięki `pthread_self`. Próba "odłączenia" już "odłączonego" wątku to UB.

```
man 3p pthread_detach
man 3p pthread_self
```

### Mutex

Żeby z wątków tego typu dało się zwrócić dane potrzebujemy zmiennych współdzielonych między wątkami. Jednak sytuacja, w której kilka wątków na raz zmienia współdzieloną zmienną prowadzi do błędów, jeśli nie zapewnimy odpowiedniej synchronizacji.

Podstawowym sposobem na zapewnienie tejże jest użycie mutexu, czyli obiektu pozwalającego tylko jednemu wątkowi naraz wejść do danej sekcji krytycznej (więcej o tym w wykładzie). 


Mutex inicjalizujemy funkcją `pthread_mutex_init`, a gdy skończymy go używać niszczymy `pthread_mutex_destroy`.

```
int pthread_mutex_init(pthread_mutex_t *restrict mutex,
   const pthread_mutexattr_t *restrict attr);
```

Podobnie jak przy `pthread_create` możemy tu podać dodatkowe atrybuty - dla uzyskania domyślnego zachowania po prostu przekazujemy `NULL`

Mając utworzony mutex wątek może go zająć używając funkcji `pthread_mutex_lock`. Ta funkcja blokuje wykonanie programu do czasu, aż mutex będzie wolny - po czym zajmuje go dla jednego z czekających wątków. Funkcja ta może zakończyć się błędem tylko w bardzo specyficznych sytuacjach (więcej o nich na SOP2), dlatego w programach niżej nie będziemy tego sprawdzać i nie jest to wymagane na laboratorium.

Po zajęciu mutexu i wykonaniu niezbędnych operacji w sekcji krytycznej wątek powinien zwolnić mutex funkcją `pthread_mutex_unlock`. Warto pamiętać o tym, żeby w programie sekcja krytyczna była możliwie krótka - jej wydłużenie sprawia, że pozostałe wątki muszą dłużej czekać.

Z mutexami trzeba bardzo uważać. Łatwo o zakleszczenie, np. gdy dany wątek spróbuje zająć dany mutex dwa razy pod rząd (bez zwolnienia go pomiędzy). Dodatkowo mutex może być odblokowany tylko przez ten sam wątek, który go zablokował - próba odblokowania z innego wątku to UB.

{{< answer "Uwaga"  >}}
Nigdy nie należy kopiować mutexów (np. `pthread_mutex_t mtx1_copy = mtx1`)

POSIX tego zabrania, taki skopiowany mutex może nie działać poprawnie, jego zachowanie może być bardzo nieprzewidywalne.
{{< /answer  >}}


```
man 3p pthread_mutex_destroy
man 3p pthread_mutexattr_destroy
man -k pthread_mutexattr_set
man 3p pthread_mutex_lock
```

### Zadanie

Cel:
Napisać program symulujący wizualizację rozkładu dwumianowego za pomocą deski Galtona (Galton Board) z 11 pojemnikami na kulki.
Program ma przyjmować dwa parametry:
- k ... liczbę wątków zrzucających kulki,
- n ... całkowitą liczbę kulek do zrzucenia (w sumie).

Każdy wątek ma zrzucać kulki pojedynczo i po każdym rzucie aktualizuje licznik kulek dla odpowiedniego pojemnika.
Główny wątek co sekundę sprawdza czy symulacja została zakończona (nie korzystamy z funkcji `pthread_join`).
Po zrzuceniu wszystkich kulek główny wątek ma wypisać liczby kulek w pojemnikach, całkowitą liczbę kulek i otrzymaną "wartość oczekiwaną" przy dowolnym numerowaniu pojemników.

Co student musi wiedzieć:

- man 3p pthread_mutex_destroy (cały opis)
- man 3p pthread_mutex_lock
- man 3p pthread_mutex_unlock
- man 3p pthread_detach
- man 3p pthread_attr_init
- man 3p pthread_attr_destroy
- man 3p pthread_attr_setdetachstate
- man 3p pthread_attr_getdetachstate
- deska Galtona na <a href="https://pl.wikipedia.org/wiki/Deska_Galtona"> stronie.</a>

**prog18.c**:
{{< includecode "prog18.c" >}}

### Uwagi i pytania

Wszystkie dane konieczne do pracy wątku są przekazywane przez strukturę `thrower_args_t`, wynik jego pracy to modyfikacja w
tablicy `bins`, znowu nic nie jest przekazywane przez zmienne globalne.

W programie mamy dwa muteksy chroniące dostęp do liczników oraz całą tablicę muteksów chroniących dostęp do komórek
tablicy `bins` (po jednym na komórkę). Zatem muteksów jest `BIN_COUNT+2`.

W programie tworzymy wątki typu "detached" czyli nie ma potrzeby (ani możliwości) czekać na ich zakończenie, stąd brak
`pthread_join`, za to nie wiemy kiedy wątki robocze skończą działanie, musimy do tego stworzyć własny test.

W programie muteksy są inicjowane zarówno automatycznie jak i dynamicznie, jako zmienne automatyczne muteksy są prostsze
w tworzeniu ale trzeba z góry znać liczbę muteksów. Muteksy jako zmienne dynamiczne nie mają tego ograniczenia ale
trzeba inicjować i usuwać mutex w kodzie.

Czy dane przekazane przez `thrower_args_t` są współdzielone pomiędzy wątki?
{{< answer  >}} Częściowo tak, wspólne dane muszą być chronione przy wielodostępie, stąd muteksy dla liczników i koszy. {{< /answer >}}

Czemu używamy wskaźnika  do przekazania `shared_state_t`?
{{< answer  >}}  Współdzielimy te dane, nie chcemy mieć lokalnych kopii zupełnie niezależnych od innych wątków, chcemy mieć jedną kopię tych danych dla wszystkich wątków. {{< /answer >}}

Ten program używa  dużo muteksów, czy może być ich mniej?
{{< answer  >}}  Tak, w skrajnym wypadku wystarczyłby 1 ale kosztem równoległości, możliwe są też rozwiązania pośrednie np. po jednym na liczniki i jeden wspólny na kosze. To ostatnie rozwiązanie, pomimo zmniejszenia równoległości, może okazać się szybsze bo liczne operacje na muteksach są dodatkowym obciążeniem dla systemu. {{< /answer >}}

Metoda czekania na zakończenie się  wątków liczących polega na okresowym sprawdzaniu czy licznik kul zrzuconych jest równy sumie kul w programie, czy jest to optymalne rozwiązanie?
{{< answer  >}}  Nie jest. To jest tzw. soft busy waiting, ale bez użycia zmiennych warunkowych (które omówimy później) nie możemy tego zrobić lepiej. {{< /answer >}}

Czy wszystkie wątki w tym programie naprawdę pracują?
{{< answer  >}}   Nie, zwłaszcza gdy będzie ich dużo. Możliwe jest tzw. zagłodzenie wątku, czyli niedanie mu szansy na pracę. W tym programie działania wątku są naprawdę szybkie, a tworzenie nowych wątków dość czasochłonne, może się tak stać, że wątki utworzone jako ostatnie nie będą miały co robić bo te wcześniejsze przerzucą wszystkie kulki wcześniej. Jako sprawdzenie dodaj do wątków liczniki ile kulek przerzucił dany wątek i wypisz je na koniec na ekran. Można zapobiec temu zjawisku synchronizując moment rozpoczęcia pracy przez wątki, ale tu znowu nie wystarczy muteks, najlepiej taką synchronizację zrobić na barierze lub zmiennej warunkowej, a te mechanizmy poznacie później. {{< /answer >}}


## Sygnały i wątki

Sygnały (ang. signals) są asynchronicznym mechanizmem obsługi zdarzeń w systemach operacyjnych z rodziny Unix.
Umożliwiają powiadamianie procesów o wystąpieniu określonych zdarzeń systemowych, wyjątków lub żądań sterowania wykonaniem.

Każdy sygnał posiada swój domyślny sposób obsługi przez proces.
Listę sygnałów i ich domyślny sposób obsługi możesz sprawdzić w manualu
```
man 7 signal
```

W programie wielowątkowym każdy wątek może mieć swój własny zestaw blokowanych i obsługiwanych sygnałów.
Gdy wielowątkowy program odbiera sygnał, może go odebrać dowolny z wątków, który nie zablokował tego sygnału.


### Wysyłanie sygnałów

Do wysyłania sygnałów służy funkcja `kill` (`man 3p kill`).
```
int kill(pid_t pid, int sig);
```
Argument `pid` określa, do którego procesu lub grupy procesów kierowany jest sygnał:
 - `pid > 0` - sygnał jest wysyłany do procesu o PID równym `pid`
 - `pid = 0` - sygnał wysyłany jest do procesów należących do grupy procesów nadawcy (nadawca również otrzymuje sygnał)
 - `pid = -1` - sygnał wysyłany do wszystkich procesów, do których nadawca ma uprawnienia (w tym do samego siebie)
 - `pid < -1` - sygnał wysyłany jest do procesów o identyfikatorze **grupy** równym co do modułu `pid`

Argument `sig` specyfikuje jaki sygnał powinien być wysłany. Może on przyjmować następujące wartości:
 - numer sygnału - najlepiej przekazać jako jedno z makr zdefiniowanych w pliku nagłówkowym `<signal.h>` jak np. `SIGTERM`, `SIGKILL` czy `SIGUSR1`.
 - wartość zero - w takim przypadku żaden sygnał nie zostanie wysłany, a jedynie zajdzie sprawdzenie potencjalnych błędów wykonania funkcji.

Funkcja zwraca `0` w przypadku poprawnego wykonania. W przeciwnym wypadku zwracana jest wartość `-1` i ustawiana jest odpowiednia wartość zmiennej `errno`.

POSIX udostępnia możliwość wysłania sygnału do konkretnego wątku poprzez funkcję `pthread_kill` (`man 3p pthread_kill`):

```
int pthread_kill(pthread_t thread, int sig);
```

Używając jej tylko wybrany wątek otrzymuje dany sygnał. Jeśli go blokuje, otrzyma go od razu po zdjęciu blokady.


### Obsługa sygnałów

Historycznie rzecz biorąc, sygnały są starszym mechanizmem niż wątki.
W związku z tym istnieją dwa zestawy funkcji do ich obsługi - z czasów przed wprowadzeniem wątków i po ich wprowadzeniu.

Starszy sposób polegał na ustawianiu tzw. _signal handlers_ - funkcji obsługi sygnału.
W momencie przyjścia sygnału dla którego zdefiniowaliśmy funkcję obsługi wykonanie programu było przerywane na czas jej wykonania.
W programach jednowątkowych był to w praktyce jedyny sposób, posiadał on jednak wady.
Ponieważ sygnał mógł przyjść w dowolnym momencie, mógł przerwać wywołanie syscalli (jak `read` albo `write`) oraz innych funkcji systemowych.
Powodowało to, że trzeba było zawsze sprawdzać, czy dane wywołanie funkcji nie zostało przerwane sygnałem (errno `EINTR`) i odpowiednio je restartować.
W efekcie bardzo komplikowało to programy.

Aby obsługiwać sygnały starszym sposobem używamy funkcji takich jak `sigaction` (`man 3p sigaction`) czy `sigprocmask` (`man 3p pthread_sigmask`).
Jednak wiele z tych funkcji nie działa w programach wielowątkowych - np. o `sigprocmask` możemy przeczytać w manualu, że działa tylko w programach jednowątkowych, a jego zachowanie w programach wielowątkowych jest niezdefiniowane.
Ze względu na to oraz wspomniane wyżej problemy (a było ich jeszcze więcej, np. konieczność używania zmiennych globalnych) nie będziemy stosować podejścia opartego o signal handlers na laboratorium.

Zamiast tego omówimy nowsze podejście.
Polega ono na wydelegowaniu jednego wątku tylko do obsługi sygnału.
Ogólnie rzecz biorąc schemat wygląda następująco:
1. Blokujemy odbieranie sygnałów we wszystkich wątkach.
2. Tworzymy wątek, który w pętli blokująco czeka na sygnał (on jako jedyny może je odbierać).
3. Po otrzymaniu sygnału wspomniany wątek sygnalizuje to innym wątkom np. poprzez współdzieloną zmienną (lub inne mechanizmy, które poznamy w przyszłości).


### Ustawianie maski

W programie wielowątkowym do ustawienia maski sygnałów należy użyć funkcji `pthread_sigmask`, która ustawia maskę sygnałów lokalną dla danego wątku (`man 3p pthread_sigmask`).

Wątki dziedziczą maskę sygnałów po wątku, który je utworzył.

Aby całkowicie zablokować sygnał, należy go zablokować we wszystkich wątkach programu. W przeciwnym razie wątek, który nie blokuje ani nie obsługuje danego sygnału odbierze go, i wykona domyślną akcję - czyli najczęściej zakończy cały program.

Funkcja `pthread_sigmask` określa, w jaki sposób zdefiniowana przez nas maska sygnałów ma wpłynąć na aktualną maskę sygnałów wątku.
Przyjrzyjmy się jej definicji:
```
int pthread_sigmask(int how, const sigset_t *restrict set,
           sigset_t *restrict oset);
```

Jak możemy zauważyć funkcja ta przyjmuje kolejno argumenty:
- `how` typu `int` określa w jaki sposób nowa maska ma wpłynąć na aktualną maskę. Dostępne opcje:
  - `SIG_BLOCK` - wynikowa maska sygnałów jest sumą zbiorów maski wskazanej przez `set` i aktualnej maski sygnałów (określamy jakie sygnały chcemy __dodać__ do maski).
  - `SIG_SETMASK` - wynikowa maska sygnałów jest maską sygnałów wskazywaną przez `set`.
  - `SIG_UNBLOCK` - wynikowa maska sygnałów jest przecięciem aktualnej maski i dopełnieniem zbioru maski wskazanej przez `set` (Określamy jakie sygnały chcemy __usunąć__ z maski).

- `set` typu `const sigset_t *` to wskaźnik na maskę, na podstawie której chcemy modyfikować poprzednią maskę.
- `oset` typu `sigset_t *` jest wskaźnikiem na obiekt do którego chcemy zapisać maskę sygnałów sprzed edycji.


Na przykład:

```C
sigset_t mask, oldmask;
sigemptyset(&mask);
sigaddset(&mask, SIGUSR1);
pthread_sigmask(SIG_BLOCK, &mask, &oldmask);
```

spowoduje dodanie `SIGUSR1` do listy blokowanych sygnałów w aktualnym wątku.

### Czekanie na sygnał

Do czekania na sygnał możemy użyć funkcji `sigwait` (`man 3p sigwait`):

```
int sigwait(const sigset_t *restrict set, int *restrict sig);
```

W pierwszym parametrze umieszczamy zestaw sygnałów na które chcemy czekać.
Powinny być one zablokowane w danym wątku.
Drugi parametr `sig` jest wyjściowy - zostanie tam umieszczony numer sygnału który przerwał wywołanie `sigwait`.

### Zadanie

Cel:
Napisać program, który przyjmuje jeden parametr 'k' i co sekundę wyświetla listę liczb, początkowo od 1 do k. 
Program ma obsługiwać dwa sygnały za pomocą oddzielnego wątku. Wątek ten po otrzymaniu sygnału podejmuje następujące akcje:
- `SIGINT` (C-c) ... usuwa losową liczbę z listy (jeżeli lista jest pusta to nic nie robi),
- `SIGQUIT` (C-\\) ... ustawia flagę 'STOP' i kończy swoje działanie.

Wątek główny ma za zadanie co sekundę wyświetlić listę lub, jeżeli ustawiona jest flaga 'STOP', poprawnie zakończyć swoje działanie.

Co student musi wiedzieć:

- man 3p pthread_sigmask
- man 3p sigwait

**prog19.c**:
{{< includecode "prog19.c" >}}

### Uwagi i pytania

W strukturze argumentów `argsSignalHandler_t` przekazujemy wskazania na dane współdzielone przez oba wątki czyli tablicę i
flagę STOP oraz muteksy je chroniące. Dodatkowo maskę sygnałów i tid wątku obsługi sygnałów, które to dane nie są
współdzielone.

Delegowanie oddzielnego wątku do obsługi sygnałów jest typowym i wygodnym sposobem radzenia sobie w programach
wielowątkowych.

Ile wątków jest w tym programie?
{{< answer  >}} Dwa, wątek główny utworzony przez system (każdy proces ma ten jeden wątek) oraz wątek utworzony przez nas w kodzie.  {{< /answer >}}

Czy metoda czekania na wątek jest w tym programie równie słaba jak w poprzednim?
{{< answer  >}}   Nie,  tutaj sprawdzanie co sekundę jest częścią zadania, gdyby jednak nie było to i tak unikniemy busy waitingu bo możemy się synchronizować na `pthread_join`. {{< /answer >}}

Czemu nie sprawdzamy błędów wywołań funkcji systemowych związanych z pozyskaniem i zwolnieniem muteksów?
{{< answer  >}} Podstawowy typ muteksu (a taki używamy w tym programie) nie sprawdza i nie raportuje błędów. {{< /answer >}}

## Anulowanie wątków

Program może anulować wątek poprzez użycie funkcji `pthread_cancel`.

```
man 3p pthread_cancel
```

To jak wątek zareaguje na `pthread_cancel` zależy od jego ustawień, ustawianych funkcjami:

```
int pthread_setcancelstate(int state, int *oldstate);
int pthread_setcanceltype(int type, int *oldtype);
man 7 pthreads (specifically the "Cancellation Points" section)
```

W szczególności wątek może ignorować anulowanie poprzez ustawienie `PTHREAD_CANCEL_DISABLE` jak również z powrotem na nie reagować poprzez `PTHREAD_CANCEL_ENABLE`. Domyślnie anulowanie jest włączone.

Typ anulacji (__cancellation type__) definiuje w jaki sposób wątek się zakończy po anulowaniu.
W przypadku `PTHREAD_CANCEL_DEFERRED` (domyślna wartość) wątek zakończy się na najbliższym "cancellation point".
W przypadku `PTHREAD_CANCEL_ASYNCHRONOUS` wątek zakończy się tak szybko, jak to możliwe.

Ogólnie rzecz biorąc bezpieczniej jest używać `PTHREAD_CANCEL_DEFERRED` jako że anulowanie asynchroniczne może prowadzić do nieoczywistych błędów, wątek nie ma jak po sobie "posprzątać" (o czym niżej).

### Cleanup handlers

Zwykle zakończenie wątku w trakcie może prowadzić do problemów, takich jak zakleszczenia (wątek zablokował mutex i już go nie odblokuje), resource leak (nie zwolnił zasobów), itd.

Aby temu zapobiec możliwe jest zdefiniowanie tzw. "funkcji czyszczących" (ang. __cleanup handlers__), które zostaną wywołane, gdy wątek zakończy się w niestandardowy sposób (przez anulowanie lub `pthread_exit`). Taka funkcja ma sygnaturę:

```
void function(void* arg);
```

i może zostać przypisana do wątku poprzez wywołanie `pthread_cleanup_push`.

```
void pthread_cleanup_push(void (*routine)(void*), void *arg);
```

Jak widać, jest nieco podobna do `pthread_create` - poza samą funkcją przekazujemy też jej parametry jako `void*`.

Przy zakończeniu wątku wszystkie funkcje czyszczące zostaną wywołane w odwrotnej kolejności niż były dodawane.

Funkcje czyszczące mogą być też usunięte przez wywołanie:

```
void pthread_cleanup_pop(int execute);
```

Ciekawostką jest tutaj argument `execute`, który pozwala wywołać usuwaną funkcję przed usunięciem.

Na każde wywołanie `pthread_cleanup_push` musi przypadać odpowiadające mu `pthread_cleanup_pop`.

```
man 3p pthread_cleanup_pop
```

### Czekanie na anulowane wątki

Na anulowane wątki możemy czekać używając `pthread_join`. Jeśli wątek został anulowany wskaźnik przekazany jako `value_ptr` zostanie ustawiony na `PTHREAD_CANCELED`.

```
man 3p pthread_join
man 3p pthread_exit (sekcja RATIONALE)
```


### Zadanie
Cel:
Napisać program symulujący losy studentów wydziału MiNI. Program ma następujące argumenty:
- n <= 100 ... liczba nowych studentów,

Program przechowuje liczniki studentów na 1, 2, 3 roku oraz inżynierów.

Wątek główny: Inicjuje studentów, a przez następne 4 sekundy, w losowych odstępach czasu (100-300ms) wyrzuca jednego studenta (anuluje wątek). 
Po czterech sekundach, czeka na zakończenie działania studentów i wypisuje liczbę inżynierów oraz wyrzuconych osób. 

Wątek studenta: Każdy student jest nowo-utworzonym wątkiem. Student dodaje się do licznika 1. roku, po sekundzie odejmuje się z tego licznika
i dodaje do 2. roku. Analogicznie po sekundzie przechodzi do 3. roku i po jeszcze jednej sekundzie do inżynierów. Student jest zawsze przygotowany na opuszczenie uczelni.

Co student musi wiedzieć:

- man 3p pthread_cancel
- man 3 pthread_cleanup_push
- man 3 pthread_cleanup_pop
- man 7 time
- man 3p clock_getres

**prog20.c**
{{< includecode "prog20.c" >}}

### Uwagi i pytania

Wątkom przekazuje się strukturę z aktualnym rokiem oraz z wskazaniem na 4 liczniki z muteksami, struktura `argsModify_t`
nie powiela błędu z zadania 2 czyli nie przekazuje indywidualnych kopii zbyt wielu wskaźników.

Struktura `studentsList_t` jest używana jedynie przez wątek główny, nie jest "widziana" przez wątki studentów.

"Sprytna" inicjalizacja struktury `yearCounters_t` nie zadziała z archaicznymi standardami języka C (c89/c90). Warto
wiedzieć, oczywiście używamy wszelkich dobrodziejstw nowszych standardów.

Cleanup handlery w funkcji wątku służą do bezpiecznego usunięcia studenta z licznika roku w razie anulowania w czasie
spania, bez nich takie anulowanie pozostawiłoby studenta na roku do końca działania programu!

Pamiętaj, że `pthread_cleanup_push` musi być sparowany z `pthread_cleanup_pop` w obrębie tego samego bloku {}

Ile w programie występuje mutexów i co chronią?
{{< answer  >}} Dokładnie 4, każdy chroni inny współdzielony licznik. {{< /answer >}}

Czy aktualny rok studenta musi być częścią struktury `argsModify_t`?
{{< answer  >}} Nie, równie dobrze mógłby być automatyczną zmienną utworzoną w wątku, nie byłaby wtedy potrzebna struktura `argsModify_t`, wątkom przekazywalibyśmy wskaźnik na strukturę `yearCounters`.  {{< /answer >}}

Co to znaczy, że wątek ma stan anulowania `PTHREAD_CANCEL_DEFERRED`?
{{< answer  >}} Anulowanie nastąpi dopiero podczas wywołania funkcji z listy funkcji "cancellation points" {{< /answer >}}

Które z funkcji użytych w funkcji wątku są punktami anulowania wątku?
{{< answer  >}} W tym kodzie  tylko `nanosleep` (wywołany z `msleep`). {{< /answer >}}

Skąd wiemy, które funkcje są takimi punktami?
{{< answer  >}} `man 7 pthreads` {{< /answer >}}

Co oznacza jedynka w wywołaniu: `pthread_cleanup_pop(1);`?
{{< answer  >}} Oznacza, że poza zdjęciem handlera ze stosu jest on też wykonywany. {{< /answer >}}

Kiedy jest zmniejszany licznik roku?
{{< answer  >}} W dwóch przypadkach, podczas anulowania (rzadki przypadek) oraz  podczas zdjęcia handlera `decrement_counter` ze stosu cleanup handlerów. {{< /answer >}}

W algorytmie losowania wątku do anulowania jest spory błąd logiczny, gdzie i jakie niesie zagrożenie?
{{< answer  >}} Losowy  wybór wątku do anulowania  może trwać bardzo długo gdy na dużej liście wątków zostanie np. tylko 1 nie anulowany.  Można to zaobserwować, wywołując program z parametrem 10. {{< /answer >}}

Jako ćwiczenie popraw sposób losowania "żyjącego" wątku do anulowania.

Zwróć uwagę na sposób odliczenia 4 sekund w losowych interwałach za pomocą `clock_gettime` i `nanosleep`,  to można zmienić, dodając wywołanie funkcji `alarm` i odbierając sygnał `SIGALRM` funkcją `sigwait` w osobnym wątku. Rozwiązanie takie można wykonać jako ćwiczenie.

Wykonaj przykładowe zadania. Podczas laboratorium będziesz miał więcej czasu oraz dostępny startowy kod, jeśli jednak wykonasz poniższe zadania w przewidzianym czasie, to znaczy, że jesteś dobrze przygotowany do zajęć.

- [Zadanie 1]({{< ref "/sop1/lab/l3/example1" >}}) ~60 minut
- [Zadanie 2]({{< ref "/sop1/lab/l3/example2" >}}) ~120 minut
- [Zadanie 3]({{< ref "/sop1/lab/l3/example3" >}}) ~100 minut
- [Zadanie 4]({{< ref "/sop1/lab/l3/example4" >}}) ~120 minut

## Kody źródłowe z treści tutoriala

{{% codeattachments %}}
