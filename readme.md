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
| `theory/` | Theory and formulas in `.tex`, one subfolder for each topic above |
| `tools/` | What runs in the terminal: `stress.sh` for brute force tests and `hash.py` to check typed code |
| `latex/` | Notebook generator |
| `pdf/` | Generated notebook and reference material |

Code lives in `.cpp` files, and the theory in `.tex` files inside `theory/`. Folders may have subfolders.

## Conventions

The code assumes `#define int long long` and `#define float double`.

### Comments

Every file starts with a title line, with the name, what it does and the memory it uses:

```cpp
// Name: what it does S(memory)
```

A file with a single function also has its time on the title line:

```cpp
// Name: what it does O(time) S(memory)
```

Below the title of a struct comes one line for each public function:

```cpp
// name(params): requirement | what it does O(time)
```

The functions that the user customizes, like `apply` and `good`, come first and have no cost. Then come the notes, one per line, at the end of the header:

```cpp
// Note: something to keep in mind
```

A file with several standalone functions has the comment above each one, with the signature:

```cpp
// name(params): requirement | what it does O(time) S(memory)
```

- **what it does** uses math when possible, like `a[l] + ... + a[r]` or `a[i] = v[i]`
- **O(time)** and **S(memory)** go at the end, after a single space, with lowercase variables, and `S(...)` appears only when the function allocates memory
- **requirement** appears only when forgetting it gives a wrong answer without any error
- anything that does not fit a function, like identities, ranges of values or costs that are amortized or valid only in special cases, becomes a `Note`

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
bash generate.sh "Thawan's Notebook" -compact   # custom title and a flag
```

The PDF is saved at `pdf/notebook.pdf`.

| Flag | Effect |
| --- | --- |
| `-black` | Every section in black instead of the color gradient |
| `-half` | Pages of half a sheet, two per landscape A4 page |
| `-compact` | Tighter lines and letters, and the lines with only closing braces of the `.cpp` joined to the line above |
| `-modern` | Text in a sans serif font, and the code in JetBrains Mono when the font is installed |

### How it works

1. Each folder of the root becomes a section, in alphabetical order, skipping `latex/`, `pdf/` and hidden folders.
2. Every `.cpp`, `.py`, `.sh` and `.tex` inside it, subfolders included, becomes an item with a gray bar, sorted by path.
3. `.tex` files are included as text and the others as code, with indentation reduced to 2 spaces and blank lines merged.
4. In the comments, the `//` is hidden and the `O(...)` and `S(...)` at the end of a line go to the right, or to a line of their own when they do not fit.
5. Each line that closes a block gets a hash from `tools/hash.py`, so code typed in a contest can be checked against the notebook.
6. A numbered table of contents comes first, and `pdflatex` runs twice to resolve it.

### Customization

| File | Purpose |
| --- | --- |
| `latex/header.tex` | Layout: page, columns, fonts, colors and table of contents |
| `latex/logo.png` | Image to the left of the title |
| `latex/team.png` | Image to the right of the title |

To add a section, create a folder in the root. To add an item, add a file to a folder.
