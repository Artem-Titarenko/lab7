# Лабораторна № 7 — облік спортивного інвентарю
Тітаренко Артем. C++17, CMake 3.16+, GCC/Clang; для Windows — WSL.

InventoryItem — абстрактний інтерфейс без полів, з virtual-деструктором
та чотирма чисто віртуальними const-методами: describe,
restorationCostCents, maxUsers, clone. Реалізації:
IndividualEquipment та TeamEquipment. InventoryRegistry володіє
елементами через vector<unique_ptr<InventoryItem>>.

## Фінальна програма та перевірки
```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug -DENABLE_SANITIZERS=ON
cmake --build build -j2
ctest --test-dir build --output-on-failure
./build/inventory_tests
./build/inventory_demo
```
24 тести doctest і CTest. Заголовок doctest 2.4.11 включено до
third_party; завантажень під час збирання не потрібно.
На MSVC застосовуються /W4 /utf-8; ASan/UBSan налаштовані для GCC/Clang.

LeakSanitizer у середовищі підготовки несумісний із ptrace. Тут:
```sh
ASAN_OPTIONS=detect_leaks=0 ctest --test-dir build --output-on-failure
ASAN_OPTIONS=detect_leaks=0 ./build/inventory_demo
```
ASan/UBSan активні, але відсутність витоків LSan тут не підтверджував.
На локальному Linux/WSL повторіть перевірки з detect_leaks=1.

## Поведінка інвентарю
Індивідуальне спорядження: фіксована невід'ємна вартість відновлення
і один допустимий користувач. Командний комплект: users >= 2,
вартість = sharedCostCents + perUserCostCents * users.
Обидві складові невід'ємні; переповнення int64_t перевіряється
конструктором до обчислення вартості. Назви непорожні, не лише
ASCII-пробіли, без керувальних ASCII-символів.
Ціни зберігаються в цілих євроцентах, без похибок float/double.

Основна демонстрація:
- ракетка: 3000 центів, 1 користувач;
- волейбольний комплект: 2000 + 500 * 12 = 8000 центів, 12 користувачів;
- скакалка: 1000 центів, 1 користувач;
- разом: 12000 центів, тобто 120.00 EUR;
- максимум користувачів: 12; фільтр maxUsers >= 2 повертає один опис.

У print, totalRestorationCostCents, mostUsers і filterDescriptions
немає імен конкретних типів, dynamic_cast або typeid. Третя реалізація
DemoEquipment у examples додає 7000 центів і має 20 користувачів.
Для неї алгоритми колекції не змінюються: нова сума 19000 центів,
максимум 20, фільтр повертає два описи. Для підключення достатньо
нового класу та одного виклику add у місці побудови даних.

## Коваріантний clone і володіння
InventoryItem::clone() const повертає InventoryItem*. Нащадки звужують
результат до IndividualEquipment* та TeamEquipment*. Це коваріантність
вказівників, яку вимагає завдання. Smart pointer не має такої
коваріантності, тому результат треба негайно взяти під unique_ptr:
```cpp
std::unique_ptr<InventoryItem> copy{item.clone()};
```
Клон — новий незалежний об'єкт того самого динамічного типу.
У тестах перевірено typeid, різні адреси та незалежність після rename.
InventoryRegistry::clone копіює всю різнорідну колекцію через цей метод.
Звичайне копіювання колекції заборонено; переміщення дозволено.

add приймає unique_ptr за значенням, відхиляє nullptr і порушення
числового контракту. Переданий об'єкт у разі відмови знищується,
наявна колекція не змінюється. mostUsers повертає невласний const-вказівник,
для порожньої колекції — nullptr, при нічиїй — перший елемент.
Такий вказівник чинний до видалення його елемента або clear.
filterDescriptions приймає std::function-предикат; порожній предикат
відхиляється. Сумарна вартість перевіряється на переповнення.

## Ізольовані досліди
```sh
cmake -S . -B build-exp -DENABLE_SANITIZERS=ON -DBUILD_EXPERIMENTS=ON
cmake --build build-exp -j2
ASAN_OPTIONS=detect_leaks=0 ./build-exp/binding_static
ASAN_OPTIONS=detect_leaks=0 ./build-exp/binding_virtual
ASAN_OPTIONS=detect_leaks=0 ./build-exp/nonvirtual_fixed
ASAN_OPTIONS=detect_leaks=0 ./build-exp/nonvirtual_bad
```
У binding_static виклик describe через базове посилання дає Base equipment.
У binding_virtual ті самі виклики дають Individual equipment та Team equipment.
Передавання конкретної бази за значенням дає Base equipment в обох
збірках: це навмисне зрізання. Реальний InventoryItem абстрактний,
тому параметр за значенням і спроба створити базовий об'єкт не компілюються.

nonvirtual_bad навмисно завершується помилкою ASan
new-delete-type-mismatch. У nonvirtual_fixed повернуто virtual;
обидва елементи знищуються через деструктори DemoTeam та DemoItem.
Фінальна бібліотека завжди має правильний віртуальний деструктор.

Окремі очікувані помилки компіляції:
```sh
g++ -std=c++17 -Isrc -fsyntax-only experiments/abstract_instance.cpp
g++ -std=c++17 -Isrc -fsyntax-only experiments/abstract_by_value.cpp
g++ -std=c++17 -Isrc -fsyntax-only experiments/bad_override.cpp
```
Останній файл пропускає const перед override: компілятор відхиляє
сигнатуру, яка не збігається з чисто віртуальним методом.

## Де містяться результати
- src/inventoryitem.h/.cpp: інтерфейс і спільна функція виведення.
- src/individualequipment.*, src/teamequipment.*: конкретні реалізації.
- src/inventoryregistry.*: поліморфні алгоритми та володіння.
- examples/demoequipment.h: третя реалізація для перевірки розширення.
- tests/test_polymorphism.cpp: 24 тести та статичні перевірки.
- docs/interface.md: структура інтерфейсу й контракти.
- docs/tests.md: перелік тестових сценаріїв.
- docs/tests_output.txt, docs/ctest_output.txt: 24/24 тестів.
- docs/demo_output.txt: фактичний вивід демонстрації.
- docs/binding_static.txt, docs/binding_virtual.txt: зв'язування та зрізання.
- docs/virtual_destructor_before.txt, docs/virtual_destructor_after.txt: ASan.
- docs/*_error.txt: реальні очікувані помилки компіляції.
- docs/extension.txt: підключення третьої реалізації без правок алгоритмів.
- docs/build_output.txt, docs/sanitizers.txt: чисте фінальне збирання.
- docs/commit.txt, docs/git_log.txt: локальні коміти lab07-polymorphism.
- lab07-polymorphism.bundle: історія Git без віддаленої публікації.

Відновити локальний репозиторій:
```sh
git clone lab07-polymorphism.bundle lab07_repository
```
Для здачі перенесіть файли у власний навчальний репозиторій,
повторіть перевірки та опублікуйте гілку lab07-polymorphism.
