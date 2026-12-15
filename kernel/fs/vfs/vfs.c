#include "kernel/fs/vfs.h"
#include "structs.h"

#define VFS_PATH_COMPONENT_MAX      128

int vfs_read(vfs_node_t* node, unsigned int offset, void* buffer, unsigned int size) {
    if (!node || !node->operations || !node->operations->read) {
        return -1;
    }

    return node->operations->read(node, offset, buffer, size);
}

int vfs_write(vfs_node_t* node, unsigned int offset, const void* buffer, unsigned int size) {
    if (!node || !node->operations || !node->operations->write) {
        return -1;
    }

    return node->operations->write(node, offset, buffer, size);
}

vfs_node_t* vfs_lookup(vfs_node_t* directory, const char* name) {
    if(!directory || !name) {
        return NULL;
    }

    if(directory->type != VFS_NODE_DIRECTORY) { 
        return NULL;
    }

    if(!directory->operations || !directory->operations->lookup) {
        return NULL;
    }

    return directory->operations->lookup(directory, name);
}

vfs_node_t* vfs_lookup_path(vfs_node_t* root, const char* path) {
    if(!root || !path) {
        return NULL;
    }

    vfs_node_t* current = root;
    while(*path == '/') {
        path++;
    }
    if(*path == '\0') {
        return root;
    }
    
    char component[VFS_PATH_COMPONENT_MAX];
    while(*path) {
        unsigned int length = 0;
        while(*path && *path != '/') {
            if(length >= VFS_PATH_COMPONENT_MAX - 1) {
                return NULL;
            }
            component[length++] = *path++;
        }
        component[length] = '\0';
        while(*path == '/') {
            path++;
        }
        if(length == 0) {
            continue;
        }

        if(current->type != VFS_NODE_DIRECTORY) {
            return NULL;
        }

        if (component[0] == '.' && component[1] == '\0') {
            continue;
        }

        current = vfs_lookup(current, component);

        if (!current) {
            return NULL;
        }
    }
    return current;
}