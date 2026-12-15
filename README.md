# Ants Colony

## Structure

- `include/ants/` contains the public headers, grouped by domain, behaviors,
  inventory, and simulation.
- `src/app/` contains the application entry point.
- `src/domain/`, `src/inventory/`, and `src/simulation/` contain the matching
  implementations.

## Build

```sh
cmake -S . -B build
cmake --build build
```

## Utilisation

Le programme ouvre la fenêtre SFML et génère le terrain aux dimensions du
sujet (**211 × 201**). La simulation avance jusqu'à la mort de la reine, au
maximum de sa durée de vie de dix ans. La graine est choisie automatiquement.
Installer SFML 3 (par exemple `sudo apt install libsfml-dev` sur Ubuntu), puis
lancer sans argument :

```sh
./build/ants_colony
```

Sans SFML, la version terminal peut être compilée avec
`-DANTS_WITH_SFML=OFF`, puis lancée de la même façon.

La fenêtre simule environ 100 heures par seconde. Espace met en pause ;
fermer la fenêtre arrête la simulation. À la fin, la fenêtre reste ouverte.
Les cases inexplorées sont grisées ; les cases explorées sont vert pâle.
Nourriture et obstacles gardent leur couleur propre, assombrie tant qu'ils
n'ont pas été explorés. La colonie est brune ; la reine magenta ; les
éclaireuses bleues, ouvrières orange (jaunes quand elles rapportent de la
nourriture), soldats rouges et esclavagistes violets.
Les cases libres foncent avec leur niveau de phéromones : les pistes des
ouvrières apparaissent comme des traits sombres, d'autant plus noirs qu'elles
sont empruntées. Dans la version terminal, une piste est notée `~`.
Plusieurs fourmis sur une même case peuvent se masquer.