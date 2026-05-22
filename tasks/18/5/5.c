#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <json-c/json.h>

typedef struct {
    unsigned char *data;
    size_t size;
    size_t cap;
} Buffer;

static void buf_init(Buffer *b) {
    b->data = NULL;
    b->size = 0;
    b->cap = 0;
}

static void buf_free(Buffer *b) {
    free(b->data);
    b->data = NULL;
    b->size = 0;
    b->cap = 0;
}

static void buf_reserve(Buffer *b, size_t add) {
    if (b->size + add <= b->cap) {
        return;
    }

    size_t new_cap = (b->cap ? b->cap : 64);
    while (new_cap < b->size + add) {
        new_cap *= 2;
    }

    unsigned char *new_data = realloc(b->data, new_cap);
    if (new_data == NULL) {
        free(b->data);
        exit(1);
    }

    b->data = new_data;
    b->cap = new_cap;
}

static void buf_push_byte(Buffer *b, unsigned char x) {
    buf_reserve(b, 1);
    b->data[b->size++] = x;
}

static void buf_push_data(Buffer *b, const void *src, size_t n) {
    if (n == 0) {
        return;
    }
    buf_reserve(b, n);
    memcpy(b->data + b->size, src, n);
    b->size += n;
}

static void buf_push_int32(Buffer *b, int32_t x) {
    buf_push_data(b, &x, 4);
}

static void buf_push_double(Buffer *b, double x) {
    buf_push_data(b, &x, 8);
}

static void buf_push_cstring(Buffer *b, const char *s) {
    size_t len = strlen(s);
    buf_push_data(b, s, len);
    buf_push_byte(b, 0);
}

static void write_element(Buffer *b, const char *name, json_object *obj);

static void write_document(Buffer *b, json_object *obj, int is_array) {
    Buffer tmp;
    buf_init(&tmp);

    if (is_array) {
        int n = json_object_array_length(obj);
        for (int i = 0; i < n; i++) {
            char name[32];
            snprintf(name, sizeof(name), "%d", i);
            write_element(&tmp, name, json_object_array_get_idx(obj, i));
        }
    } else {
        json_object_object_foreach(obj, key, val) {
            write_element(&tmp, key, val);
        }
    }

    int32_t total_size = (int32_t)(4 + tmp.size + 1);
    buf_push_int32(b, total_size);
    buf_push_data(b, tmp.data, tmp.size);
    buf_push_byte(b, 0);

    buf_free(&tmp);
}

static void write_element(Buffer *b, const char *name, json_object *obj) {
    json_type t = json_object_get_type(obj);

    if (t == json_type_string) {
        const char *s = json_object_get_string(obj);
        int32_t len = (int32_t)strlen(s) + 1;

        buf_push_byte(b, 2);
        buf_push_cstring(b, name);
        buf_push_int32(b, len);
        buf_push_data(b, s, len - 1);
        buf_push_byte(b, 0);
    }
    else if (t == json_type_double || t == json_type_int) {
        double x = json_object_get_double(obj);

        buf_push_byte(b, 1);
        buf_push_cstring(b, name);
        buf_push_double(b, x);
    }
    else if (t == json_type_boolean) {
        buf_push_byte(b, 8);
        buf_push_cstring(b, name);
        buf_push_byte(b, json_object_get_boolean(obj) ? 1 : 0);
    }
    else if (t == json_type_null) {
        buf_push_byte(b, 10);
        buf_push_cstring(b, name);
    }
    else if (t == json_type_object) {
        buf_push_byte(b, 3);
        buf_push_cstring(b, name);
        write_document(b, obj, 0);
    }
    else if (t == json_type_array) {
        buf_push_byte(b, 4);
        buf_push_cstring(b, name);
        write_document(b, obj, 1);
    }
}

int main(void) {
    json_object *root = json_object_from_file("input.txt");
    if (root == NULL) {
        return 1;
    }

    json_type t = json_object_get_type(root);
    if (t != json_type_object && t != json_type_array) {
        json_object_put(root);
        return 1;
    }

    Buffer outbuf;
    buf_init(&outbuf);

    write_document(&outbuf, root, t == json_type_array);

    FILE *out = fopen("output.txt", "wb");
    if (out == NULL) {
        buf_free(&outbuf);
        json_object_put(root);
        return 1;
    }

    fwrite(outbuf.data, 1, outbuf.size, out);

    fclose(out);
    buf_free(&outbuf);
    json_object_put(root);

    return 0;
}