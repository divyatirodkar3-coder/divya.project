#include <stdio.h>
#include <string.h>
#include "inventory.h"

#define DATA_FILE "inventory.dat"

/* ------------------------------------------------------------------ */
/* Internal helper: open the file, seek to the record for the given id */
/* Returns 1 if found (file pointer positioned at that record), 0 if not. */
/* Caller must close the file. */
static int find_record(FILE *fp, int id, long *offset_out) {
    Item tmp;
    long offset = 0;

    rewind(fp);
    while (fread(&tmp, sizeof(Item), 1, fp) == 1) {
        if (tmp.id == id) {
            if (offset_out) *offset_out = offset;
            return 1;
        }
        offset += (long)sizeof(Item);
    }
    return 0;
}

/* ------------------------------------------------------------------ */
int add_item(const Item *item) {
    if (!item || item->id <= 0) return 0;

    /* Reject duplicate IDs */
    FILE *fp = fopen(DATA_FILE, "rb");
    if (fp) {
        Item tmp;
        while (fread(&tmp, sizeof(Item), 1, fp) == 1) {
            if (tmp.id == item->id && !tmp.is_deleted) {
                fclose(fp);
                return 0; /* duplicate */
            }
        }
        fclose(fp);
    }

    fp = fopen(DATA_FILE, "ab");
    if (!fp) return 0;
    int written = (int)fwrite(item, sizeof(Item), 1, fp);
    fclose(fp);
    return written == 1 ? 1 : 0;
}

/* ------------------------------------------------------------------ */
int get_item(int id, Item *out) {
    if (!out || id <= 0) return 0;

    FILE *fp = fopen(DATA_FILE, "rb");
    if (!fp) return 0;

    Item tmp;
    int found = 0;
    while (fread(&tmp, sizeof(Item), 1, fp) == 1) {
        if (tmp.id == id && !tmp.is_deleted) {
            *out = tmp;
            found = 1;
            break;
        }
    }
    fclose(fp);
    return found;
}

/* ------------------------------------------------------------------ */
int update_item(int id, const Item *updated) {
    if (!updated || id <= 0) return 0;

    FILE *fp = fopen(DATA_FILE, "r+b");
    if (!fp) return 0;

    long offset;
    if (!find_record(fp, id, &offset)) {
        fclose(fp);
        return 0;
    }

    /* Check item is not soft-deleted before updating */
    Item existing;
    fseek(fp, offset, SEEK_SET);
    if (fread(&existing, sizeof(Item), 1, fp) != 1 || existing.is_deleted) {
        fclose(fp);
        return 0;
    }

    Item to_write = *updated;
    to_write.id = id;          /* preserve original id */
    to_write.is_deleted = 0;   /* keep active */

    fseek(fp, offset, SEEK_SET);
    int written = (int)fwrite(&to_write, sizeof(Item), 1, fp);
    fclose(fp);
    return written == 1 ? 1 : 0;
}

/* ------------------------------------------------------------------ */
int delete_item(int id) {
    if (id <= 0) return 0;

    FILE *fp = fopen(DATA_FILE, "r+b");
    if (!fp) return 0;

    long offset;
    if (!find_record(fp, id, &offset)) {
        fclose(fp);
        return 0;
    }

    Item tmp;
    fseek(fp, offset, SEEK_SET);
    if (fread(&tmp, sizeof(Item), 1, fp) != 1) {
        fclose(fp);
        return 0;
    }

    if (tmp.is_deleted) {
        fclose(fp);
        return 0; /* already deleted */
    }

    tmp.is_deleted = 1;
    fseek(fp, offset, SEEK_SET);
    int written = (int)fwrite(&tmp, sizeof(Item), 1, fp);
    fclose(fp);
    return written == 1 ? 1 : 0;
}

/* ------------------------------------------------------------------ */
int list_items(Item *buffer, int max_items) {
    if (!buffer || max_items <= 0) return 0;

    FILE *fp = fopen(DATA_FILE, "rb");
    if (!fp) return 0;

    Item tmp;
    int count = 0;
    while (count < max_items && fread(&tmp, sizeof(Item), 1, fp) == 1) {
        if (!tmp.is_deleted) {
            buffer[count++] = tmp;
        }
    }
    fclose(fp);
    return count;
}
