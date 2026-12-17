# ZPO_Projekt
## Uruchamianie testów jednostkowych

Projekt wykorzystuje framework **Catch2** oraz narzędzie **CTest** (pobierane automatycznie przez CMake `FetchContent`).

Aby skonfigurować, zbudować i uruchomić wszystkie testy jednym poleceniem:

```bash
cmake -B build && cmake --build build && ctest --test-dir build --output-on-failure
