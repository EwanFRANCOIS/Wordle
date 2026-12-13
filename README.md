# Wordle en C++

Un Wordle en console écrit en C++. Un mot français de 5 lettres est tiré au hasard dans une liste, et il faut le deviner en 5 tentatives maximum.

## Règles du jeu

- Le mot à trouver fait **5 lettres**.
- Vous avez **5 tentatives** pour le deviner.
- À chaque tentative, tapez un mot de 5 lettres puis validez avec Entrée. Chaque lettre est colorée :

| Couleur | Signification |
|---------|---------------|
| Vert | La lettre est dans le mot, **à la bonne position** |
| Jaune | La lettre est dans le mot, **mais à une autre position** |
| Gris | La lettre n'est **pas** dans le mot |

- Un mot qui ne fait pas 5 lettres est refusé, et ne compte pas comme une tentative.
- Vous gagnez si vous trouvez le mot, vous perdez si les 5 tentatives sont épuisées (le mot est alors révélé).

### Exemple

```
Entrez un mot : chien
c h i e n        (e en vert, les autres en gris)
Il vous reste 4 tentative(s).
```

> Tapez les mots **sans accents** et de préférence en minuscules, comme dans la liste de mots.

## Contenu du projet

```
.
├── CMakeLists.txt
├── main.cpp
├── FrenchWordsList     # liste de mots, un mot par ligne
└── README.md
```

Le fichier `FrenchWordsList` est lu au lancement : il doit se trouver dans le **répertoire depuis lequel vous lancez le jeu**.

## Installation

### Windows

**Prérequis** : un compilateur C++ (MinGW-w64 ou MSVC), CMake et Git.

**Option A : avec CLion (le plus simple)**

1. Ouvrez le dossier du projet dans CLion.
2. Dans *Run > Edit Configurations*, mettez **Working directory** sur le dossier du projet (`$ProjectFileDir$`).
3. Cochez *Emulate terminal in output console* pour afficher les couleurs.
4. Cliquez sur Run.

**Option B : en ligne de commande**

Dans PowerShell ou Windows Terminal :

```powershell
git clone <url-du-depot>
cd <nom-du-dossier>
cmake -S . -B build
cmake --build build
```

Puis lancez le jeu depuis la racine du projet (là où se trouve `FrenchWordsList`) :

```powershell
.\build\Wordle.exe
```

Avec Visual Studio ou MSVC, l'exécutable peut se trouver dans `build\Debug\Wordle.exe`.

> Utilisez **Windows Terminal** ou **PowerShell** pour voir les couleurs. L'ancienne console `cmd.exe` peut afficher des caractères `←[32m` au lieu des couleurs.

### Linux

**Prérequis** (Debian / Ubuntu) :

```bash
sudo apt update
sudo apt install build-essential cmake git
```

Sur Fedora : `sudo dnf install gcc-c++ cmake git`. Sur Arch : `sudo pacman -S base-devel cmake git`.

**Compilation** :

```bash
git clone <url-du-depot>
cd <nom-du-dossier>
cmake -S . -B build
cmake --build build
```

Sans CMake, une simple commande suffit :

```bash
g++ -std=c++17 main.cpp -o Wordle
```

## Lancer le jeu

Depuis la **racine du projet**, pour que `FrenchWordsList` soit trouvé :

```bash
# Linux
./build/Wordle

# Windows (PowerShell)
.\build\Wordle.exe
```

> Le nom `Wordle` correspond au nom de l'exécutable défini dans `CMakeLists.txt` (`add_executable`). Adaptez-le si le vôtre est différent.

## Problèmes courants

**« Erreur lors de l'ouverture du fichier »**
Le programme ne trouve pas `FrenchWordsList`. Lancez-le depuis le dossier qui contient ce fichier, ou, dans CLion, réglez le *Working directory* sur la racine du projet. Vous pouvez aussi ajouter cette ligne à la fin de `CMakeLists.txt` pour copier la liste à côté de l'exécutable :

```cmake
configure_file(FrenchWordsList ${CMAKE_CURRENT_BINARY_DIR}/FrenchWordsList COPYONLY)
```

**Des `←[32m` s'affichent à la place des couleurs (Windows)**
Utilisez Windows Terminal ou PowerShell, ou cochez *Emulate terminal in output console* dans CLion.

**Un mot avec accent est refusé ou mal affiché**
Les accents (é, è, ç...) prennent plusieurs octets en UTF-8 et ne sont pas gérés. Utilisez une liste de mots sans accents.

## Idées d'amélioration

- Gérer correctement les lettres en double (le vrai Wordle les traite en deux passes).
- Vérifier que le mot saisi existe dans la liste.
- Gérer les accents (UTF-8).
- Afficher un clavier récapitulatif des lettres déjà testées.
