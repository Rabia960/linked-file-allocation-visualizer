#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_BLOCKS 40
#define MAX_FILES  20
#define NAME_LEN   32
#define END_OF_FILE -1
#define FREE_BLOCK  -2

typedef struct {
    int id;
    int allocated;
    int next_block; // Points to next block index, END_OF_FILE (-1), or FREE_BLOCK (-2)
    char owner[NAME_LEN];
} DiskBlock;

typedef struct {
    char name[NAME_LEN];
    int start_block;
    int end_block;
    int length;
    int active;
} DirectoryEntry;

DiskBlock disk[MAX_BLOCKS];
DirectoryEntry directory[MAX_FILES];
int file_count = 0;

void init_disk() {
    for (int i = 0; i < MAX_BLOCKS; i++) {
        disk[i].id = i;
        disk[i].allocated = 0;
        disk[i].next_block = FREE_BLOCK;
        strcpy(disk[i].owner, "FREE");
    }
    for (int i = 0; i < MAX_FILES; i++) {
        directory[i].active = 0;
    }
    file_count = 0;
}

int count_free_blocks() {
    int count = 0;
    for (int i = 0; i < MAX_BLOCKS; i++) {
        if (!disk[i].allocated) count++;
    }
    return count;
}

int find_file_index(const char *name) {
    for (int i = 0; i < MAX_FILES; i++) {
        if (directory[i].active && strcmp(directory[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

// Allocate using randomly chosen scattered free blocks
int allocate_random(const char *name, int num_blocks) {
    if (find_file_index(name) != -1) {
        printf("[ERROR] File '%s' already exists.\n", name);
        return 0;
    }
    if (num_blocks <= 0 || num_blocks > count_free_blocks()) {
        printf("[ERROR] Insufficient free blocks (Requested: %d, Available: %d).\n",
               num_blocks, count_free_blocks());
        return 0;
    }

    int free_indices[MAX_BLOCKS];
    int f_idx = 0;
    for (int i = 0; i < MAX_BLOCKS; i++) {
        if (!disk[i].allocated) free_indices[f_idx++] = i;
    }

    // Fisher-Yates shuffle to simulate scattered non-contiguous allocation
    for (int i = f_idx - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        int temp = free_indices[i];
        free_indices[i] = free_indices[j];
        free_indices[j] = temp;
    }

    // Link the selected blocks sequentially via next_block pointers
    for (int i = 0; i < num_blocks; i++) {
        int curr = free_indices[i];
        disk[curr].allocated = 1;
        strncpy(disk[curr].owner, name, NAME_LEN - 1);
        disk[curr].owner[NAME_LEN - 1] = '\0';
        disk[curr].next_block = (i == num_blocks - 1) ? END_OF_FILE : free_indices[i + 1];
    }

    // Insert into Directory Table
    for (int i = 0; i < MAX_FILES; i++) {
        if (!directory[i].active) {
            strncpy(directory[i].name, name, NAME_LEN - 1);
            directory[i].name[NAME_LEN - 1] = '\0';
            directory[i].start_block = free_indices[0];
            directory[i].end_block = free_indices[num_blocks - 1];
            directory[i].length = num_blocks;
            directory[i].active = 1;
            file_count++;
            break;
        }
    }

    printf("[OK] Allocated '%s' (%d blocks): Start=%d -> End=%d\n",
           name, num_blocks, free_indices[0], free_indices[num_blocks - 1]);
    return 1;
}

// Allocate using a specific sequence of block numbers
int allocate_manual(const char *name, int blocks[], int num_blocks) {
    if (find_file_index(name) != -1) {
        printf("[ERROR] File '%s' already exists.\n", name);
        return 0;
    }
    if (num_blocks <= 0) return 0;

    for (int i = 0; i < num_blocks; i++) {
        int b = blocks[i];
        if (b < 0 || b >= MAX_BLOCKS || disk[b].allocated) {
            printf("[ERROR] Block %d is invalid or already allocated.\n", b);
            return 0;
        }
        for (int j = i + 1; j < num_blocks; j++) {
            if (blocks[i] == blocks[j]) {
                printf("[ERROR] Duplicate block %d in chain.\n", b);
                return 0;
            }
        }
    }

    for (int i = 0; i < num_blocks; i++) {
        int curr = blocks[i];
        disk[curr].allocated = 1;
        strncpy(disk[curr].owner, name, NAME_LEN - 1);
        disk[curr].owner[NAME_LEN - 1] = '\0';
        disk[curr].next_block = (i == num_blocks - 1) ? END_OF_FILE : blocks[i + 1];
    }

    for (int i = 0; i < MAX_FILES; i++) {
        if (!directory[i].active) {
            strncpy(directory[i].name, name, NAME_LEN - 1);
            directory[i].name[NAME_LEN - 1] = '\0';
            directory[i].start_block = blocks[0];
            directory[i].end_block = blocks[num_blocks - 1];
            directory[i].length = num_blocks;
            directory[i].active = 1;
            file_count++;
            break;
        }
    }

    printf("[OK] Manually allocated '%s' (%d blocks)\n", name, num_blocks);
    return 1;
}

// Traverse pointer chain from Start Block until END_OF_FILE (-1)
void traverse_file(const char *name) {
    int idx = find_file_index(name);
    if (idx == -1) {
        printf("[ERROR] File '%s' not found.\n", name);
        return;
    }

    int curr = directory[idx].start_block;
    int hops = 0;
    printf("\nTraversing '%s' (Start: %d, End: %d):\n  ",
           name, directory[idx].start_block, directory[idx].end_block);

    while (curr != END_OF_FILE) {
        printf("[Block %02d | next: %2d]", curr, disk[curr].next_block);
        curr = disk[curr].next_block
