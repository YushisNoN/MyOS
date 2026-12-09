#include "kernel/fs/ramfs.h"
#include "memory/heap.h"
#include "structs.h"

typedef struct ramfs_entry {
    vfs_node_t node;
    char* name;
    
    unsigned char* data;
    
    unsigned int capacity;
    
    struct ramfs_entry* children;
    struct ramfs_entry* next;
} ramfs_entry_t;

static vfs_node_t* root_node = NULL;


static unsigned int ramfs_strlen(const char* str) {
    unsigned int length = 0;
    while(str[length]) {
        length++;
    }
    return length;
}
static int ramfs_strcmp(const char* a, const char* b) {
    while (*a && *b && *a == *b) {
        a++;
        b++;
    }

    return (unsigned char)*a - (unsigned char)*b;
}
static void ramfs_memcpy(void* destination, const void* source, unsigned int size) {
    unsigned char* dst = destination;
    const unsigned char* src = source;
    for (unsigned int i = 0; i < size; i++) {
        dst[i] = src[i];
    }
}

static ramfs_entry_t* ramfs_entry_from_node(vfs_node_t* node) {
    if(!node) {
        return NULL;
    }

    return (ramfs_entry_t*)node->private_data;
}

static int ramfs_read(vfs_node_t* node, unsigned int offset, void* buffer, unsigned int size) {
    if(!node || !buffer || node->type != VFS_NODE_FILE) {
        return -1;
    }
    ramfs_entry_t* entry = ramfs_entry_from_node(node);
    if(!entry) {
        return -1;
    }

    if(offset >= node->size) {
        return 0;
    }

    unsigned int available = node->size - offset;
    if(size > available) {
        size = available;
    }
    ramfs_memcpy(buffer, entry->data + offset, size);
    return (int)size;
}

static int ramfs_write(vfs_node_t* node, unsigned int offset, const void* buffer, unsigned int size) {
    if(!node || !buffer || node->type != VFS_NODE_FILE) {
        return -1;
    }
    
    ramfs_entry_t* entry = ramfs_entry_from_node(node);

    if(!entry) {
        return -1;
    }

    if(size > 0x7FFFFFFFU) {
        return -1;
    }

    if(size > 0xFFFFFFFFU - offset) {
        return -1;
    }

    unsigned int required = offset + size;
    if(required > entry->capacity) {
        unsigned int new_capacity = entry->capacity ? entry->capacity : 64;
        while(new_capacity < required) {
            if(new_capacity > 0x7FFFFFFFU / 2) {
                new_capacity = required;
                break;
            }
            new_capacity *= 2;
        }
        unsigned char* new_data = kmalloc(new_capacity);
        if(!new_data) {
            return -1;
        }

        if(entry->data) {
            ramfs_memcpy(new_data, entry->data, node->size);
            kfree(entry->data);
        }

        entry->data = new_data;
        entry->capacity = new_capacity;
    }
    ramfs_memcpy(entry->data + offset, buffer, size);

    if(required > node->size) {
        node->size = required;
    }

    return (int)size;
}
static vfs_node_t* ramfs_lookup_operation(vfs_node_t* directory, const char* name);

static vfs_operations_t ramfs_operations = {
    .read = ramfs_read,
    .write = ramfs_write,
    .lookup = ramfs_lookup_operation
};

static vfs_node_t* ramfs_create_node(vfs_node_t* parent, const char* name, unsigned int type) {
    if(!name || !name[0]) {
        return NULL;
    }

    if(parent && parent->type != VFS_NODE_DIRECTORY) {
        return NULL;
    }

    if(parent && ramfs_lookup(parent, name)) {
        return NULL;
    }

    ramfs_entry_t* entry = kmalloc(sizeof(ramfs_entry_t));
    if(!entry) {
        return NULL;
    }

    unsigned int name_length = ramfs_strlen(name);
    entry->name = kmalloc(name_length + 1);
    if(!entry->name) {
        kfree(entry);
        return NULL;
    }

    ramfs_memcpy(entry->name, name, name_length + 1);
    entry->data = NULL;
    entry->capacity = 0;
    entry->children = NULL;
    entry->next = NULL;

    entry->node.name = entry->name;
    entry->node.type = type;
    entry->node.size = 0;
    entry->node.private_data = entry;
    entry->node.operations = &ramfs_operations;

    if (parent) {
        ramfs_entry_t* parent_entry =
            ramfs_entry_from_node(parent);

        if (!parent_entry) {
            kfree(entry->name);
            kfree(entry);
            return NULL;
        }

        entry->next = parent_entry->children;
        parent_entry->children = entry;
    }

    return &entry->node;
}

vfs_node_t* ramfs_lookup(vfs_node_t* directory, const char* name) {
    if (!directory || !name) {
        return NULL;
    }

    if (directory->type != VFS_NODE_DIRECTORY) {
        return NULL;
    }

    ramfs_entry_t* entry =
        ramfs_entry_from_node(directory);

    if (!entry) {
        return NULL;
    }

    ramfs_entry_t* child = entry->children;

    while (child) {
        if (ramfs_strcmp(child->name, name) == 0) {
            return &child->node;
        }

        child = child->next;
    }

    return NULL;
}


vfs_node_t* ramfs_create_file(vfs_node_t* parent, const char* name) {
    return ramfs_create_node( parent, name, VFS_NODE_FILE);
}


vfs_node_t* ramfs_create_directory(vfs_node_t* parent, const char* name) {
    return ramfs_create_node(parent, name, VFS_NODE_DIRECTORY);
}


int ramfs_init(void) {
    if (root_node) {
        return 0;
    }
    root_node = ramfs_create_node(NULL, "/", VFS_NODE_DIRECTORY);
    return root_node ? 0 : -1;
}


vfs_node_t* ramfs_root(void) {
    return root_node;
}

static vfs_node_t* ramfs_lookup_operation(vfs_node_t* directory, const char* name) {
    return ramfs_lookup(directory, name);
}