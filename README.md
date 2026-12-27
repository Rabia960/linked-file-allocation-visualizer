# Linked File Allocation Visualizer

An interactive Operating Systems project that demonstrates **linked file allocation**, a file-storage technique in which a file is stored as a chain of disk blocks connected through pointers.

The project includes a browser-based disk simulator and a C source file illustrating the underlying allocation data structures and operations.

## Features

### Interactive disk simulator

- Visualizes a disk containing 40 blocks.
- Allocates files using randomly selected free blocks or a manually selected block sequence.
- Displays each block's allocation status, owner, and next-block pointer.
- Draws pointer connections to show how non-contiguous blocks form a linked chain.
- Maintains a directory table containing each file's start block and end block.
- Traverses a file's linked chain with a visual read animation.
- Deletes files and releases their allocated blocks.
- Displays allocated and free block counts, along with a simulated terminal log.
- Includes separate views for the simulator, C source display, and Operating Systems concepts.

### Allocation model

The simulator uses these pointer values:

| Value | Meaning |
| --- | --- |
| `-2` | Free block |
| `-1` | End of file (EOF) |
| Block index | Next block in the file's chain |

For example, a file can be stored as:

```text
Block 02 → Block 14 → Block 07 → Block 29 → EOF
```

The blocks do not need to be physically adjacent. Each block points to the next block in the file.

## How to run

### Browser simulator

No build step or package installation is required.

1. Clone the repository:
   ```bash
   git clone https://github.com/Rabia960/linked-file-allocation-visualizer.git
   ```
2. Open the repository folder.
3. Open `index.html` in a modern web browser.

You can also serve the folder with a local static server if preferred.

### C source

The repository includes `src/linkedfile-allocation.c` as a C implementation/reference. **The current file is incomplete: it ends inside `traverse_file()` and is not yet a standalone compilable program.** Complete the remaining function and add a `main()` entry point before compiling it.

## Concepts demonstrated

- Linked file allocation
- Disk blocks and non-contiguous storage
- Pointer-based block chaining
- Directory entries and start/end block references
- Sequential file access
- Block allocation and deallocation
- End-of-file markers

## Advantages and limitations of linked allocation

| Advantages | Limitations |
| --- | --- |
| Avoids external fragmentation because a file can use any available block. | Direct/random access is slow because the chain must be followed from the start. |
| Files can grow by linking another free block. | Each block needs space for a pointer. |
| No need to reserve one contiguous run of disk blocks. | A damaged pointer can make the rest of a file's chain inaccessible. |

## Project structure

```text
linked-file-allocation-visualizer/
├── index.html
├── README.md
└── src/
    └── linkedfile-allocation.c
```

## Tech used

- HTML
- CSS
- JavaScript
- C

---

Created as an Operating Systems microproject to make linked file allocation easier to understand through interactive visualization.
