# Passagesystem1

Ett modulärt C-baserat passersystem för hantering av passerkort, behörighetskontroll och dörrstyrning. Kortregistret sparas persistent till fil och läses in vid start. Projektet är byggt utan globala variabler med fokus på säker inmatning, defensiv minneshantering, tydlig ansvarsfördelning och testbarhet.

---

## 📂 Projektstruktur och ansvarsuppdelning

Projektet är uppdelat i separata header- och källkodsmoduler för tydlig ansvarsfördelning (*Separation of Concerns*), god läsbarhet och enkel testning:

```text
Passagesystem1/
├── include/       # Header-filer (passerkort.h, kortlista.h, door.h, safeinput.h)
├── src/           # Källkodsfiler (main.c, passerkort.c, kortlista.c, door.c, safeinput.c)
├── docs/          # Kravspecifikation, designdokument, testfall och spårbarhetsmatris
├── build/         # Genererade byggfiler (*.o, *.d) och körbar binär (ignoreras av Git)
├── .gitignore     # Konfigurationsfil för Git (exkluderar build/ och lokal testdata)
├── README.md      # Projektbeskrivning, bygg- och körinstruktioner samt testning
└── Makefile       # Automatiserad byggfil för kompilering och länkning
src/main.c – Huvudprogram som styr menyflödet (switch-meny) och samordnar anropen till modulerna utan globala variabler.

include/passerkort.h / src/passerkort.c – Definierar datatypen/strukturen för passerkort, konstanter (KORTNUMMER_MAX), behörighetsstatus och validering av kortnummer.

include/kortlista.h / src/kortlista.c – Hanterar den dynamiska listan av passerkort i heap-minnet (malloc, realloc, free), dubblett- och kapacitetskontroll samt filpersistens mot kortregister.txt.

include/door.h / src/door.c – Styr dörrkontroll, behörighetskontroll vid passageförsök, fjärröppning och tidsfördröjning via pausa_tre_sekunder (tidigare paxa) med default deny (dörren hålls låst tills giltigt och aktivt kort verifierats).

include/safeinput.h / src/safeinput.c – Säker rad- och heltalsinmatning (las_rad, las_heltal, rensa_rad) med fgets() och strtol() utan scanf().

kortregister.txt – Textfil för persistent lagring av registrerade passerkort mellan körningar.

build/ – Genererade byggfiler (.o-objektfiler, .d-beroendefiler för header-beroenden och den körbara binären passagesystem); skapas automatiskt vid bygge och ignoreras av Git.

🛠️ Bygg- och körinstruktioner
Projektet är byggt och testat i Linux / WSL (Bash).

Bygg om projektet från grunden med Makefile (med strikta kompilatorflaggor som -Wall -Wextra -Wpedantic), vilket genererar .o-objektfiler, .d-beroendefiler och den körbara filen i build/:

Bash
make clean && make
Kör den färdigbyggda binären från projektroten:

Bash
./build/passagesystem
Rensa byggfiler vid behov (make clean tar bort hela build/, inklusive .o- och .d-filer, utan att påverka källkoden i src/ och include/):

Bash
make clean
🔒 Säkerhet, minneshantering och filpersistens
1. Säker inmatning (safeinput.c)
Istället för scanf(), som riskerar buffertspill eller oändliga loopar vid felaktig typ, läses all inmatning via kontrollerade funktioner:

fgets() med buffertgräns: Strängar läses in med begränsad storlek. KORTNUMMER_MAX är satt till 7 i include/passerkort.h så att upp till 5 tecken får plats tillsammans med radbrytning (\n) och nollterminering (\0).

Buffertrensning och resttecken: Om radbrytning saknas i bufferten rensas överflödiga tecken från stdin (via rensa_rad() / bufferttömning) så att skräptecken inte läcker in i nästa menyval.

Heltalsvalidering med strtol(): Menyval och numeriska fält tolkas med strtol() så att ogiltiga tecken och felaktiga värden fångas kontrollerat.

2. Dynamisk minneshantering och defensiv logik (kortlista.c & door.c)
Säker realloc() och free(): Vid minnesallokering kontrolleras returvärdet mot NULL. Vid realloc() används en temporär pekare innan listpekaren uppdateras så att befintlig data inte går förlorad om utökningen misslyckas. Allokerat minne frigörs med free() och pekare nollställs.

Pekare och default deny: Inkommande pekare valideras mot NULL, och dörren i door.c förblir låst om inte ett giltigt, aktivt kort godkänts.

3. Persistent lagring och filfelshantering (kortregister.txt)
Filöppning och stängning: Filen läses in vid start och sparas vid ändring/avslut med NULL-kontroll vid fopen() och stängning med fclose(). Saknas filen vid första körning startar programmet kontrollerat med tom lista.

Radvis validering: Varje rad i filen kontrolleras (antal fält, format, datum/värden och dubbletter) så att tomma eller korrupta rader hoppas över utan krasch.

🔧 Förbättringar efter testning
Under testning och kodgranskning genomfördes flera konkreta förbättringar som höjde kvalitet, läsbarhet och underhållbarhet:

Tydligare moduluppdelning (door.c och safeinput.c): Att flytta inmatnings- och dörrlogik till egna moduler minskade ansvaret i main.c, gjorde koden lättare att läsa och isolerade felkällor.

Buffertstorlek för kortnummer (20 -> 5 -> 6 -> 7): En initial buffert på 20 tecken var för stor för gränsfallstester, medan 5–6 tecken krockade med \n och \0 vid fgets(). Storleken 7 löser detta exakt och gör testning av 5-teckenskoder pålitlig.

Synkroniserade fil- och funktionsnamn (paxa -> pausa_tre_sekunder och gemena modulnamn): Filnamn (kortlista.h, kortlista.c, passerkort.h) och funktionsnamn synkroniserades genomgående, inklusive namnbytet från paxa till pausa_tre_sekunder för tydligare avsikt i koden.

Datumfält och kapacitetsgränser: Anpassning av datumfältets storlek (t.ex. [11] för YYYY-MM-DD + \0) samt stegvis testning av kapacitetsgränser och dubblettkontroll gav säkrare validering.

Skärpt rad- och indatavalidering: Bättre hantering av tomma/korrupta filrader och oväntad terminalinmatning förhindrar krascher och resttecken i stdin.

🧪 Självständig testning och felsökning
Systemet har testats i terminalen genom att bygga med make clean && make och köra ./build/passagesystem mot både normalfall, gränsfall och felaktig data:

Lägga till och lista kort: Verifierat registrering och listning av giltiga kortnummer (1–5 tecken), inklusive ledande nollor (t.ex. 01234) och alfanumeriska koder.

Gränsvärden och ogiltig inmatning: Testat tomma strängar, för långa koder, ogiltiga tecken, dubbletter, okända/inaktiva kort samt felaktiga menyval för att bekräfta att stdin rensas och programmet inte kraschar.

Behörighet och dörrkontroll: Testat växling av behörighet, passageförsök med/utan behörighet och fjärröppning inklusive fördröjningen i pausa_tre_sekunder.

Filpersistens och korrupt fil: Testat sparning och återläsning via kortregister.txt samt testat korrupta rader, tomma rader och dubbletter via en tillfällig testkopia (som togs bort efter testning) för att säkerställa att ogiltiga rader hanteras utan krasch.


*Verifiering:* Öppna förhandsgranskningen i VS Code (`Ctrl+Shift+V`) eller på GitHub efter att du klistrat in texten och kontrollera att alla tre `bash`-kodblocken har egna start- och slutmarkeringar (` ```bash ` och ` ``` `) och att inga lösa ord hamnar utanför kodrutorna.