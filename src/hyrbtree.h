#ifndef HYRBTREE_H
#define HYRBTREE_H

#include <stdint.h>
#include <stddef.h>

#define HY_RBNODE_GET_UOBJ(n)   \
    ((void* )((uintptr_t)((n)->uobj) & ~(uintptr_t)(0x1)))

#define HY_RBNODE_GET_COLOR(n) \
    ((uintptr_t)((n)->uobj) & (uintptr_t)(0x1))

#define HY_RBNODE_RED                           0
#define HY_RBNODE_BLACK                         1

#define HY_RBTREE_INIT_ROOT_ERROR               -1
#define HY_RBTREE_INSERT_RBELEM_EXISTED         -2
#define HY_RBTREE_INSERT_RBNODE_NONEMPTY        -3
#define HY_RBTREE_DELETE_RBNODE_ERROR           -4
#define HY_RBTREE_REPLACE_OLD_ERROR             -5
#define HY_RBTREE_REPLACE_NEW_NONEMPTY          -6
#define HY_RBTREE_REPLACE_CMP_ERROR             -7
#define HY_RBTREE_CHECK_RBROOT_ERROR            -8
#define HY_RBTREE_CHECK_NIL_ERROR               -9
#define HY_RBTREE_CHECK_RED_ERROR               -10
#define HY_RBTREE_CHECK_PARENT_ERROR            -11
#define HY_RBTREE_CHECK_BST_ERROR               -12
#define HY_RBTREE_CHECK_HEIGHT_ERROR            -13
#define HY_RBTREE_FIND_UOBJ_ERROR               -14

struct hy_rbnode_t {
    void *uobj;
    struct hy_rbnode_t *parent;
    struct hy_rbnode_t *left;
    struct hy_rbnode_t *right;
};

struct hy_rbtree_t {
    struct hy_rbnode_t *(*get_rbnode)(void *uobj);

    void *(*get_rbelem)(void *uobj);

    int (*cmp_rbelem)(void *rbelem1, void *rbelem2);
    
    struct hy_rbnode_t *root;
    struct hy_rbnode_t nil;
};


int hy_rbtree_init(struct hy_rbtree_t *tree, 
        struct hy_rbnode_t *(*get_rbnode)(void *uobj),
        void* (*get_rbelem)(void *uobj),
        int (*cmp_rbelem)(void *rbelem1, void *rbelem2));
int hy_rbtree_insert(struct hy_rbtree_t *tree, void *ins_uobj, void **exist_uobj);
int hy_rbtree_delete(struct hy_rbtree_t *tree, void *del_uobj);
int hy_rbtree_replace(struct hy_rbtree_t *tree, void *old_uobj, void *new_uobj);
int hy_rbtree_check(struct hy_rbtree_t *tree);
int hy_rbtree_find(struct hy_rbtree_t *tree, void *elem, void **exist_uobj);

#endif
