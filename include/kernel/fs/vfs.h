#pragma once

#ifndef VFS_H
#define VFS_H

typedef struct vfs_node         vfs_node_t;
typedef struct vfs_operations   vfs_operations_t;

#define VFS_NODE_FILE           1
#define VFS_NODE_DIRECTORY      2

struct vfs_operations {
    int (*read)(
        vfs_node_t* node,
        unsigned int offset,
        void* buffer,
        unsigned int size
    );

    int (*write)(
        vfs_node_t* node,
        unsigned int offset,
        const void* buffer,
        unsigned int size
    );
    vfs_node_t* (*lookup)(
        vfs_node_t* directory,
        const char* name
    );
};

struct vfs_node {
    const char* name;
    unsigned int type;
    unsigned int size;

    void* private_data;

    vfs_operations_t* operations;
};

int vfs_read(vfs_node_t* node, unsigned int offset, void* buffer, unsigned int size);

int vfs_write(vfs_node_t* node, unsigned int offset, const void* buffer, unsigned int size);

vfs_node_t* vfs_lookup(vfs_node_t* directory, const char* name);
vfs_node_t* vfs_lookup_path(vfs_node_t* root, const char* path);

#endif