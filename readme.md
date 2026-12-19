# Competitive Programming Library

Algorithms, data structures and theory for competitive programming, organized by topic, with a generator that turns everything into a PDF notebook for contests.

## Structure

| Folder | Content |
| --- | --- |
| `combinatorial/` | Combinatorics and counting |
| `dynamic-programming/` | Dynamic programming and its optimizations |
| `extra/` | General techniques that do not fit a single topic |
| `geometry/` | Computational geometry |
| `graph/` | Graphs and trees |
| `math/` | Mathematics: number theory, modular arithmetic, transforms and algebra |
| `square-root/` | Square root decomposition techniques |
| `string/` | String algorithms and data structures |
| `structs/` | Data structures |
| `tools/` | What runs in the terminal: `stress.sh` for brute force tests and `hash.py` to check typed code |
| `latex/` | Notebook generator |
| `pdf/` | Generated notebook and reference material |

`.cpp` files hold code and `.tex` files hold theory and formulas. Folders may have subfolders.

## Conventions

The code assumes `#define int long long` and `#define float double`.

### Comments

The file starts with the name and what it does:

```cpp
// Name: what it does
```

A standalone function also has its cost on the first line:

```cpp
// Name: what it does | O(time) | S(memory)
```

Each public function has one comment above it:

```cpp
// requirement | what it does | O(time) | S(memory)
```

- **what it does** uses math when possible
- **O(time)** is always there, with lowercase variables
- **requirement** and **S(memory)** appear only when they matter: a requirement that, if forgotten, gives a wrong answer without any error, and memory that the function allocates

Internal functions have no comment.

## Notebook

### Requirements

- `g++` with C++20
- `pdflatex` (TeX Live) with the packages used in `latex/header.tex`
- `python3`, for the line hashes
- optional: the JetBrains Mono font and `ttf2tfm`, for `-modern`

### Usage

Run from the `latex/` folder. The title and the flags are optional and can come in any order:

```bash
cd latex
bash generate.sh                                # default title
bash generate.sh "Thawan's Notebook" -modern    # custom title and a flag
```

The PDF is saved at `pdf/notebook.pdf`.

| Flag | Effect |
| --- | --- |
| `-black` | Every section in black instead of the color gradient |
| `-half` | Pages of half a sheet, two per landscape A4 page |
| `-compact` | Less spacing and no blank lines in the code, to fit more per page |
| `-modern` | Text in a sans serif font, and the code in JetBrains Mono when the font is installed |

### How it works

1. Each folder of the root becomes a section, in alphabetical order, skipping `latex/`, `pdf/` and hidden folders.
2. Every `.cpp`, `.py`, `.sh` and `.tex` inside it, subfolders included, becomes an item, sorted by path. A `.tex` comes right before the code with the same name.
3. `.tex` files are included as text and the others as code, with indentation reduced to 2 spaces and blank lines merged.
4. Each line that closes a block gets a hash from `tools/hash.py`, so code typed in a contest can be checked against the notebook.
5. A numbered table of contents comes first, and `pdflatex` runs twice to resolve it.

### Customization

| File | Purpose |
| --- | --- |
| `latex/header.tex` | Layout: page, columns, fonts, colors and table of contents |
| `latex/logo.png` | Image to the left of the title |
| `latex/team.png` | Image to the right of the title |

To add a section, create a folder in the root. To add an item, add a file to a folder.
