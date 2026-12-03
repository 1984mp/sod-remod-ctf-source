# SoD ReMoD CTF v1.0.0

**Восстановление и портирование утраченного CTF-мода SoD MoD 1.01n для Quake III Arena на версию игрового движка 1.32.**

[Русская версия](#русская-версия) | [English version](#english-version)

---

## Русская версия

SoD ReMoD CTF — проект по восстановлению и портированию старого утраченного CTF-мода **SoD MoD 1.01n**, который существует только для **Quake III Arena 1.11-1.16n**.

Оригинальный код был утерян около 20 лет назад. Цель проекта — восстановить игровые механики и особенности поведения мода на основе сохранившихся материалов, оригинального QVM, декомпиляции и реверс-инжиниринга.

Это не создание нового мода с нуля, а попытка максимально точно восстановить оригинальную игровую механику и адаптировать её к коду Quake III Arena 1.32.

## Основные особенности

### Восстановление оригинальных механик

- Восстановлена характерная физика BFG: скольжение, притяжение, полёты и специальные импульсы.
- Восстановлена оригинальная система knockback (отбрасывания).
- Восстановлена механика BFG-фрагментов: при взрыве создаются четыре дополнительных взрывных снаряда.
- Восстановлены оригинальные параметры оружия и боезапаса.
- Добавлена автоматическая регенерация боеприпасов.
- Исправлена громкость взрывов BFG и его фрагментов.
- Убрано раздражающее покачивание камеры при получении урона.

### Характеристики игрока

- Максимальное здоровье: **300 HP**.
- Регенерация здоровья: **+10 HP каждые 2 секунды**.
- Максимальная броня: **200 AP**.
- Скорость передвижения: **390 units/s**.

### Capture the Flag (CTF)

- Восстановлены звуки захвата и потери флага.
- Флаг выпадает при смерти игрока.
- Оружие не выпадает при смерти.
- На картах доступны подборы брони, флагов и Power-up.
- Автоматическое восстановление боезапаса.
- Восстановлена оригинальная механика **Flag Hang** — особенность старого движка, позволявшая флагу оставаться подвешенным в воздухе.
- Механика Flag Hang повторно реализована с использованием корректного кода для Quake III Arena 1.32.

## Оружие

Параметры ниже описывают текущую конфигурацию оружия в SoD ReMoD CTF. Множитель `×3` учитывает используемое в моде масштабирование урона.

### Gauntlet

- Скорость атаки: **5 атак/с**.
- Прямой урон: **100 × 3 = 300**.
- Восстановлены оригинальные knockback и сила.

Один удар убивает игрока без брони, но броня позволяет выжить. При столкновениях игроков, движущихся навстречу друг другу с трамплинов, возможны нестандартные ситуации.

### Machinegun

- Скорость атаки: **20 атак/с**.
- Прямой урон: **15 × 3 = 45** за попадание.

### Shotgun

- Скорость атаки: **2 атаки/с**.
- Урон одной дробинки: **15 × 3 = 45**.
- Количество дробинок: **11**.
- Максимальный суммарный урон: **45 × 11 = 495**.

Урон высокий, но игрок с 300 HP и 200 AP может пережить.

### Grenade Launcher

- Скорость атаки: **2,5 атаки/с**.
- Скорость гранаты: **700 units/s**.
- Время до взрыва: **2500 мс**.
- Прямой урон: **150 × 3 = 450**.
- Радиальный урон: **150 × 3 = 450**.
- Радиус взрыва: **150 units**.

Сумма урона составляет 900, но эти два типа урона от одной гранаты не суммируются для одной и той же цели.

### Historic Rocket Launcher

**Историческая роль:** в оригинальном SoD MoD ракетница использовалась для трюков и передвижения по карте, а не для нанесения урона противникам. С её помощью можно было выполнять трюки, использовать взрывной импульс и добираться до флага в труднодоступных местах. Также ракетница позволяла подвешивать флаг в углах карт.

В порте сохранена эта особенность, но добавлена новая секретная вампирская механика.

**Параметры и правила:**

- Скорость атаки: **3,3 атаки/с**.
- Прямой урон: **отсутствует**.
- Базовый радиальный урон: **75**.
- Радиальный урон при 300 HP по формуле масштабирования: **75 × 300 / 60 = 375**.
- Радиус взрыва: **120 units**.
- Урон по самому стрелку: **75 HP**.
- Ориентировочно 4–5 собственных попаданий достаточно для смерти игрока — в зависимости от текущего здоровья и брони.

**Вампиризм (Rocket Vampirism):**

- За нанесённый противникам урон возвращается **50% фактически снятого здоровья**.
- Урон, нанесённый нескольким противникам одним взрывом, суммируется при расчёте лечения.
- За каждое убийство противника ракетницей дополнительно начисляется **+150 HP**.
- Общее лечение за взрыв не ограничено фиксированным значением, но здоровье владельца не может превышать **300 HP**.

Броня играет важную роль в этой механике: она защищает от ракетного урона, но одновременно уменьшает количество урона по здоровью, учитываемого для вампирского лечения.

**Особенности knockback:**

- Если взрыв ракеты задевает противника, собственное отбрасывание стрелка уменьшается на **50%**.
- Если противников рядом нет, сохраняется обычный импульс от собственного взрыва, позволяющий выполнять rocket-jump и другие трюки с физикой взрывов.

Ракетница сочетает историческую роль оружия для передвижения с новой механикой ближнего боя.

### Railgun

- Скорость атаки: **10 атак/с**.
- Прямой урон: **30 × 3 = 90**.
- Максимальная дальность: **8192 units**.

### BFG

- Скорость атаки: **1,25 атаки/с**.
- Скорость снаряда: **2000 units/s**.
- Время до взрыва: **10000 мс**.
- Прямой урон: **75 × 3 = 225**.
- Радиальный урон: **50 × 3 = 150**.
- Радиус взрыва: **120 units**.

**Дополнительные BFG-фрагменты:**

При взрыве BFG создаются четыре дополнительных осколка.

- Количество фрагментов: **4**.
- Скорость фрагмента: **700 units/s**.
- Время до взрыва: **50 мс**.
- Прямой урон: **35 × 3 = 105**.
- Радиальный урон: **35 × 3 = 105**.
- Радиус взрыва: **150 units**.

## Техническая информация

Проект основан на восстановлении игровых механик старого SoD MoD с использованием декомпиляции оригинального QVM и методов реверс-инжиниринга.

Основная задача — перенести поведение оригинального мода на игровой код Quake III Arena 1.32, сохранив его характерную физику, баланс оружия и особенности CTF.

### Совместимость и дальнейшая работа

Основные игровые механики восстанавливаются на стороне серверного игрового модуля.

Для полного визуального и звукового соответствия оригиналу могут потребоваться дополнительные изменения `cgame` и клиентского кода. Однако это не является обязательным условием для текущей версии: игроки могут использовать разные клиентские сборки Quake III Arena.

## To-Do

- Дальнейшее исследование оригинального QVM.
- Проверка и уточнение восстановленных механик.
- Дополнительная настройка баланса оружия.
- При необходимости — восстановление оригинальных клиентских визуальных эффектов и звуков через `cgame`.

---

## English version

SoD ReMoD CTF is a restoration and porting project for the lost SoD MoD 1.01n Capture the Flag mod, which was originally available only for Quake III Arena versions 1.11–1.16n.

The original source code was lost approximately 20 years ago. The goal of this project is to recover the mod's gameplay mechanics and distinctive behavior using the surviving materials, the original QVM, decompilation, and reverse engineering.

This is not a new mod built from scratch. The aim is to reproduce the original gameplay as accurately as possible and adapt it to the Quake III Arena 1.32 codebase.

## Main features

### Restoration of original mechanics

- Restored the distinctive BFG physics: sliding, pulling, flight, and special impulses.
- Restored the original knockback system.
- Restored BFG fragment behavior: four additional explosive projectiles are spawned when the BFG explodes.
- Restored the original weapon and ammunition parameters.
- Added automatic ammunition regeneration.
- Fixed the volume of BFG explosions and BFG fragments.
- Removed the irritating camera bobbing caused by taking damage.

### Player stats

- Maximum health: **300 HP**.
- Health regeneration: **+10 HP every 2 seconds**.
- Maximum armor: **200 AP**.
- Movement speed: **390 units/s**.

### Capture the Flag (CTF)

- Restored flag capture and flag-loss sounds.
- The flag is dropped when a player dies.
- Weapons are not dropped on death.
- Armor, flags, and power-ups are available as map pickups.
- Automatic ammunition regeneration is supported.
- Restored the original **Flag Hang** mechanic — an old engine quirk that allowed the flag to remain suspended in mid-air.
- Reimplemented Flag Hang using corrected code for Quake III Arena 1.32.

## Weapons

The values below describe the current SoD ReMoD CTF weapon configuration. The `×3` multiplier represents the damage scaling used by the mod.

### Gauntlet

- Attack rate: **5 attacks/s**.
- Direct damage: **100 × 3 = 300**.
- Restored the original knockback behavior and force.

One hit kills an unarmored player, while armor can allow the target to survive. Unusual situations may occur when players collide while moving toward each other after launching from jump pads.

### Machinegun

- Attack rate: **20 attacks/s**.
- Direct damage: **15 × 3 = 45** per hit.

### Shotgun

- Attack rate: **2 attacks/s**.
- Damage per pellet: **15 × 3 = 45**.
- Number of pellets: **11**.
- Maximum total damage: **45 × 11 = 495**.

The potential damage is high, but a player with 300 HP and 200 AP can survive a hit from all pellets.

### Grenade Launcher

- Attack rate: **2.5 attacks/s**.
- Grenade speed: **700 units/s**.
- Fuse time: **2500 ms**.
- Direct damage: **150 × 3 = 450**.
- Splash damage: **150 × 3 = 450**.
- Explosion radius: **150 units**.

The potential total of direct and splash damage is 900, but these two damage types from the same grenade do not stack on a single target.

### Historic Rocket Launcher

**Historical role:** in the original SoD MoD, the Rocket Launcher was used primarily for tricks and map traversal rather than for damaging opponents. Players could perform movement tricks, use the blast impulse, and reach flags in otherwise inaccessible places. The Rocket Launcher could also be used to hang the flag in map corners.

This port preserves that characteristic while introducing a new, secret vampirism mechanic.

**Parameters and rules:**

- Attack rate: **3.3 attacks/s**.
- Direct damage: **none**.
- Base splash damage: **75**.
- Splash damage at 300 HP, using the mod's damage-scaling formula: **75 × 300 / 60 = 375**.
- Explosion radius: **120 units**.
- Self-damage: **75 HP**.
- Approximately 4–5 self-inflicted hits are enough to kill the player, depending on current health and armor.

**Rocket Vampirism:**

- Restores **50% of the actual health damage** dealt to enemies.
- Damage dealt to multiple enemies by one explosion is accumulated when calculating the healing.
- Each enemy killed with the Rocket Launcher grants an additional **+150 HP**.
- Total healing per explosion has no fixed cap, but the owner's health cannot exceed **300 HP**.

Armor plays an important role in this mechanic: it protects against rocket damage, but also reduces the amount of health damage counted toward vampirism.

**Knockback behavior:**

- If the rocket explosion hits an enemy, the shooter's self-knockback is reduced by **50%**.
- If there are no enemies nearby, the normal self-knockback is preserved, allowing rocket jumps and other tricks based on explosion physics.

The Rocket Launcher therefore combines its historic movement-oriented role with a new close-range combat mechanic.

### Railgun

- Attack rate: **10 attacks/s**.
- Direct damage: **30 × 3 = 90**.
- Maximum range: **8192 units**.

### BFG

- Attack rate: **1.25 attacks/s**.
- Projectile speed: **2000 units/s**.
- Time to explosion: **10000 ms**.
- Direct damage: **75 × 3 = 225**.
- Splash damage: **50 × 3 = 150**.
- Explosion radius: **120 units**.

**Additional BFG fragments:**

When the BFG explodes, it spawns four additional fragments.

- Number of fragments: **4**.
- Fragment speed: **700 units/s**.
- Time to explosion: **50 ms**.
- Direct damage: **35 × 3 = 105**.
- Splash damage: **35 × 3 = 105**.
- Explosion radius: **150 units**.

## Technical information

This project restores the gameplay mechanics of the old SoD MoD using decompilation of the original QVM and reverse-engineering techniques.

The main objective is to port the original mod's behavior to the Quake III Arena 1.32 game code while preserving its distinctive physics, weapon balance, and CTF mechanics.

### Compatibility and future work

The core gameplay mechanics are restored on the server-side game module.

Additional changes to `cgame` and client-side code may be required to reproduce the original visuals and sounds completely. However, these changes are not required for the current version, so players can use different Quake III Arena client builds.

## To-Do

- Continue researching the original QVM.
- Verify and refine the restored mechanics.
- Further tune weapon balance.
- Restore original client-side visual effects and sounds through `cgame`, if needed.

---

# Credits

## **SoD MoD 1.01**

Create by [SoD]*Lesdyxia* - www.sod4life.com

## **SoD MoD 1.01n (no spam)**

Hacked by NaViGaToR - www.sodmod.ga

## **SoD ReMoD CTF v1.0.0**

Remake & Port by 1984mp