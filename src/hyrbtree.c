#include "hyrbtree.h"

#define HY_RBNODE_SET_RED(n)    do { \
    (n)->uobj = (void *)((uintptr_t)((n)->uobj) & ~(uintptr_t)(0x1)); \
} while (0)

#define HY_RBNODE_SET_BLACK(n)   do { \
    (n)->uobj = (void *)((uintptr_t)((n)->uobj) | (uintptr_t)(0x1)); \
} while (0)

enum {
    HY_RBNODE_ADD_ROTATE_LL,
    HY_RBNODE_ADD_ROTATE_RL,
    HY_RBNODE_ADD_ROTATE_LR,
    HY_RBNODE_ADD_ROTATE_RR,
};

enum {
    HY_RBNODE_DEL_LEFT_SIBLING,
    HY_RBNODE_DEL_ROTATE_LL_0,
    HY_RBNODE_DEL_ROTATE_LR,
    HY_RBNODE_DEL_ROTATE_LL_1,
    HY_RBNODE_DEL_RIGHT_SIBLING,
    HY_RBNODE_DEL_ROTATE_RL,
    HY_RBNODE_DEL_ROTATE_RR_0,
    HY_RBNODE_DEL_ROTATE_RR_1,
};

int
hy_rbtree_init(struct hy_rbtree_t *tree, 
        struct hy_rbnode_t *(*get_rbnode)(void *),
        void* (*get_rbelem)(void *),
        int (*cmp_rbelem)(void *, void *))
{
    if (tree->root == &tree->nil) {
        tree->get_rbnode = get_rbnode;
        tree->get_rbelem = get_rbelem;
        tree->cmp_rbelem = cmp_rbelem;
        return 0;
    }
    
    if (tree->root != NULL) {
        return HY_RBTREE_INIT_ROOT_ERROR;
    }
    
    HY_RBNODE_SET_BLACK(&tree->nil);
    
    tree->root = &tree->nil;

    tree->get_rbnode = get_rbnode;
    tree->get_rbelem = get_rbelem;
    tree->cmp_rbelem = cmp_rbelem;

    return 0;
}

static inline void
hy_rbtree_left_rotate(struct hy_rbnode_t *node)
{
    struct hy_rbnode_t *center_node;

    center_node = node->right;
    if (node == node->parent->left) {
        node->parent->left = center_node;
    }
    else {
        node->parent->right = center_node;
    }
    center_node->parent = node->parent;

    node->parent = center_node;
    node->right = center_node->left;

    center_node->left = node;
    node->right->parent = node;
}

static inline void 
hy_rbtree_right_rotate(struct hy_rbnode_t *node)
{
    struct hy_rbnode_t *center_node;

    center_node = node->left;
    if (node == node->parent->left) {
        node->parent->left = center_node;
    }
    else {
        node->parent->right = center_node;
    }
    center_node->parent = node->parent;

    node->parent = center_node;
    node->left = center_node->right;

    center_node->right = node;
    node->left->parent = node;
}

static inline void 
hy_rbtree_insert_balance(struct hy_rbtree_t *tree, struct hy_rbnode_t *cur_node)
{
    struct hy_rbnode_t *parent_node;
    struct hy_rbnode_t *grandpa_node;
    struct hy_rbnode_t *uncle_node;
    int balance_case;

    HY_RBNODE_SET_RED(cur_node);
    parent_node = cur_node->parent;
    grandpa_node = parent_node->parent;
    
    do {
        if (parent_node == grandpa_node->left) {
            uncle_node = grandpa_node->right;
            balance_case = 0;
        }
        else {
            uncle_node = grandpa_node->left;
            balance_case = 1;
        }

        if (HY_RBNODE_GET_COLOR(uncle_node) == HY_RBNODE_RED) {
            HY_RBNODE_SET_BLACK(parent_node);
            HY_RBNODE_SET_BLACK(uncle_node);

            cur_node = grandpa_node;
            if (cur_node != tree->root) {
                HY_RBNODE_SET_RED(cur_node);

                parent_node = cur_node->parent;
                if (HY_RBNODE_GET_COLOR(parent_node) == HY_RBNODE_RED) {
                    grandpa_node = parent_node->parent;
                    continue;
                }
            }
            break;
        }
        else {
            if (cur_node != parent_node->left) {
                balance_case = balance_case + 2;
            }
            switch (balance_case) {
            case HY_RBNODE_ADD_ROTATE_LL:
                HY_RBNODE_SET_BLACK(parent_node);
                hy_rbtree_right_rotate(grandpa_node);
                break;
            case HY_RBNODE_ADD_ROTATE_RL:
                HY_RBNODE_SET_BLACK(cur_node);
                hy_rbtree_right_rotate(parent_node);
                hy_rbtree_left_rotate(grandpa_node);
                break;
            case HY_RBNODE_ADD_ROTATE_LR:
                HY_RBNODE_SET_BLACK(cur_node);
                hy_rbtree_left_rotate(parent_node);
                hy_rbtree_right_rotate(grandpa_node);
                break;
            case HY_RBNODE_ADD_ROTATE_RR:
                HY_RBNODE_SET_BLACK(parent_node);
                hy_rbtree_left_rotate(grandpa_node);
                break;
            default:
                break;
            }
            HY_RBNODE_SET_RED(grandpa_node);
            
            if (grandpa_node == tree->root) {
                if (balance_case % 3 == 0) {
                    tree->root = parent_node;
                }
                else {
                    tree->root = cur_node;
                }
                tree->root->parent = &tree->nil;
                tree->nil.left = tree->root;
            }
            break;
        }
    } while (1);
}

int
hy_rbtree_insert(struct hy_rbtree_t *tree, void *ins_uobj, void **exist_uobj)
{
    struct hy_rbnode_t *ins_node;
    struct hy_rbnode_t *cur_node;
    struct hy_rbnode_t *parent_node;
    void *ins_elem;
    void *cur_elem;
    int cmp_result;

    *exist_uobj = NULL;

    ins_node = tree->get_rbnode(ins_uobj);
    if (HY_RBNODE_GET_UOBJ(ins_node) != NULL) {
        return HY_RBTREE_INSERT_RBNODE_NONEMPTY;
    }
    
    ins_node->left = &tree->nil;
    ins_node->right = &tree->nil;

    if (tree->root != &tree->nil) {
        cur_node = tree->root;

        ins_elem = tree->get_rbelem(ins_uobj);
        do {
            cur_elem = tree->get_rbelem(HY_RBNODE_GET_UOBJ(cur_node));
            parent_node = cur_node;

            cmp_result = tree->cmp_rbelem(ins_elem, cur_elem);
            if (cmp_result < 0) {
                cur_node = cur_node->left;
                if (cur_node == &tree->nil) {
                    parent_node->left = ins_node;
                    ins_node->parent = parent_node;
                    break;
                }
            }
            else if (cmp_result > 0) {
                cur_node = cur_node->right;
                if (cur_node == &tree->nil) {
                    parent_node->right = ins_node;
                    ins_node->parent = parent_node;
                    break;
                }
            }
            else {
                *exist_uobj = HY_RBNODE_GET_UOBJ(cur_node);
                return HY_RBTREE_INSERT_RBELEM_EXISTED;
            }
        } while (1);

        ins_node->uobj = ins_uobj;
        if (HY_RBNODE_GET_COLOR(ins_node->parent) == HY_RBNODE_RED) {
            hy_rbtree_insert_balance(tree, ins_node);
        }
    }
    else {
        ins_node->uobj = ins_uobj;
        tree->root = ins_node;
        HY_RBNODE_SET_BLACK(tree->root);
        tree->root->parent = &tree->nil;
        tree->nil.left = tree->root;
    }
    
    return 0;
}

static inline void
hy_rbtree_replace_successor(struct hy_rbtree_t *tree, struct hy_rbnode_t *del_node)
{
    struct hy_rbnode_t *cur_node;
    struct hy_rbnode_t tmp_node;

    if (del_node->right != &tree->nil) {

        cur_node = del_node->right;
        while (cur_node->left != &tree->nil) {
            cur_node = cur_node->left;
        }

        if (HY_RBNODE_GET_COLOR(del_node) == HY_RBNODE_RED) {
            if (HY_RBNODE_GET_COLOR(cur_node) != HY_RBNODE_RED) {
                HY_RBNODE_SET_BLACK(del_node);
                HY_RBNODE_SET_RED(cur_node);
            }
        }
        else {
            if (HY_RBNODE_GET_COLOR(cur_node) == HY_RBNODE_RED) {
                HY_RBNODE_SET_RED(del_node);
                HY_RBNODE_SET_BLACK(cur_node);
            }
        }

        tmp_node = *cur_node;

        cur_node->left = del_node->left;
        del_node->left->parent = cur_node;
        del_node->left = &tree->nil;

        if (cur_node != del_node->right) {
            cur_node->right = del_node->right;
            del_node->right->parent = cur_node;

            del_node->right = tmp_node.right;
            tmp_node.right->parent = del_node;

            cur_node->parent = del_node->parent;
            if (del_node->parent->left == del_node) {
                del_node->parent->left = cur_node;
            }
            else {
                del_node->parent->right = cur_node;
            }

            del_node->parent = tmp_node.parent;
            if (tmp_node.parent->left == cur_node) {
                tmp_node.parent->left = del_node;
            }
            else {
                tmp_node.parent->right = del_node;
            }
        }
        else {
            cur_node->right = del_node;

            del_node->right = tmp_node.right;
            tmp_node.right->parent = del_node;

            cur_node->parent = del_node->parent;
            if (del_node->parent->left == del_node) {
                del_node->parent->left = cur_node;
            }
            else {
                del_node->parent->right = cur_node;
            }

            del_node->parent = cur_node;
        }

        if (del_node == tree->root) {
            tree->root = cur_node;
        }
    }
}

static inline void 
hy_rbtree_del_balance(struct hy_rbtree_t *tree, struct hy_rbnode_t *cur_node)
{
    struct hy_rbnode_t *parent_node;
    struct hy_rbnode_t *sibling_node;
    int balance_case;

    if (HY_RBNODE_GET_COLOR(cur_node) == HY_RBNODE_RED) {
        if (cur_node->parent->left == cur_node) {
            cur_node->parent->left = &tree->nil;
        }
        else {
            cur_node->parent->right = &tree->nil;
        }
    }
    else if (cur_node->right != &tree->nil) {
        if (cur_node->parent->left == cur_node) {
            cur_node->parent->left = cur_node->right;
        }
        else {
            cur_node->parent->right = cur_node->right;
        }
        cur_node->right->parent = cur_node->parent;
        HY_RBNODE_SET_BLACK(cur_node->right);
    }
    else if (cur_node->left != &tree->nil) {
        if (cur_node->parent->left == cur_node) {
            cur_node->parent->left = cur_node->left;
        }
        else {
            cur_node->parent->right = cur_node->left;
        }
        cur_node->left->parent = cur_node->parent;
        HY_RBNODE_SET_BLACK(cur_node->left);
        if (cur_node == tree->root) {
            tree->root = cur_node->left;
            tree->root->parent = &tree->nil;
            tree->nil.left = tree->root;
        }
    }
    else if (cur_node == tree->root) {
        tree->root = &tree->nil;
        tree->nil.left = tree->root;
    }
    else {
        parent_node = cur_node->parent;
        if (cur_node == parent_node->left) {
            parent_node->left = &tree->nil;
        }
        else {
            parent_node->right = &tree->nil;
        }
        cur_node = &tree->nil;

        do {
            balance_case = 0;

            if (cur_node == parent_node->left) {
                sibling_node = parent_node->right;
                balance_case = 4;
            }
            else {
                sibling_node = parent_node->left;
            }

            if (HY_RBNODE_GET_COLOR(sibling_node) != HY_RBNODE_RED) {
                if (HY_RBNODE_GET_COLOR(sibling_node->left) == HY_RBNODE_RED) {
                    balance_case = balance_case + 1;
                }
                if (HY_RBNODE_GET_COLOR(sibling_node->right) == HY_RBNODE_RED) {
                    balance_case = balance_case + 2;
                }

                switch (balance_case) {
                case HY_RBNODE_DEL_LEFT_SIBLING:
                case HY_RBNODE_DEL_RIGHT_SIBLING:
                    HY_RBNODE_SET_RED(sibling_node);
                    if (parent_node != tree->root) {
                        if (HY_RBNODE_GET_COLOR(parent_node) != HY_RBNODE_RED) {
                            cur_node = parent_node;
                            parent_node = cur_node->parent;
                            continue;
                        }
                        else {
                            HY_RBNODE_SET_BLACK(parent_node);
                        }
                    }
                    return ;

                case HY_RBNODE_DEL_ROTATE_LR:
                    if (HY_RBNODE_GET_COLOR(parent_node) == HY_RBNODE_RED) {
                        HY_RBNODE_SET_RED(sibling_node->right);
                    }
                    else {
                        HY_RBNODE_SET_BLACK(sibling_node->right);
                    }
                    HY_RBNODE_SET_BLACK(parent_node);
                    hy_rbtree_left_rotate(sibling_node);
                    hy_rbtree_right_rotate(parent_node);
                    break;

                case HY_RBNODE_DEL_ROTATE_LL_0:
                case HY_RBNODE_DEL_ROTATE_LL_1:
                    HY_RBNODE_SET_BLACK(sibling_node->left);
                    if (HY_RBNODE_GET_COLOR(parent_node) == HY_RBNODE_RED) {
                        HY_RBNODE_SET_RED(sibling_node);
                    }
                    else {
                        HY_RBNODE_SET_BLACK(sibling_node);
                    }
                    HY_RBNODE_SET_BLACK(parent_node);
                    hy_rbtree_right_rotate(parent_node);
                    break;

                case HY_RBNODE_DEL_ROTATE_RL:
                    if (HY_RBNODE_GET_COLOR(parent_node) == HY_RBNODE_RED) {
                        HY_RBNODE_SET_RED(sibling_node->left);
                    }
                    else {
                        HY_RBNODE_SET_BLACK(sibling_node->left);
                    }
                    HY_RBNODE_SET_BLACK(parent_node);
                    
                    hy_rbtree_right_rotate(sibling_node);
                    hy_rbtree_left_rotate(parent_node);
                    break;

                case HY_RBNODE_DEL_ROTATE_RR_0:
                case HY_RBNODE_DEL_ROTATE_RR_1:
                    HY_RBNODE_SET_BLACK(sibling_node->right);
                    if (HY_RBNODE_GET_COLOR(parent_node) == HY_RBNODE_RED) {
                        HY_RBNODE_SET_RED(sibling_node);
                    }
                    else {
                        HY_RBNODE_SET_BLACK(sibling_node);
                    }
                    HY_RBNODE_SET_BLACK(parent_node);
                    hy_rbtree_left_rotate(parent_node);
                    break;
                
                default:
                    break;
                }
                
                if (parent_node == tree->root) {
                    if (balance_case % 3 == 2) {
                        tree->root = sibling_node->parent;
                    }
                    else {
                        tree->root = sibling_node;
                    }
                    tree->root->parent = &tree->nil;
                    tree->nil.left = tree->root;
                }
                break;
            }
            else {
                HY_RBNODE_SET_BLACK(sibling_node);
                HY_RBNODE_SET_RED(parent_node);
                
                switch (balance_case) {
                case HY_RBNODE_DEL_LEFT_SIBLING:
                    hy_rbtree_right_rotate(parent_node);
                    break;
                case HY_RBNODE_DEL_RIGHT_SIBLING:
                    hy_rbtree_left_rotate(parent_node);
                    break;
                default:
                    break;
                }

                if (parent_node == tree->root) {
                    tree->root = sibling_node;
                    tree->root->parent = &tree->nil;
                    tree->nil.left = tree->root;
                }
            }
        } while (1);
    }
}

int 
hy_rbtree_delete(struct hy_rbtree_t *tree, void *uobj)
{
    struct hy_rbnode_t *del_node;
    
    del_node = tree->get_rbnode(uobj);
    if (HY_RBNODE_GET_UOBJ(del_node) != uobj) {
        return HY_RBTREE_DELETE_RBNODE_ERROR;
    }

    hy_rbtree_replace_successor(tree, del_node);
    hy_rbtree_del_balance(tree, del_node);
    del_node->uobj = NULL;
    return 0;
}

int 
hy_rbtree_replace(struct hy_rbtree_t *tree, 
        void *old_uobj, void *new_uobj)
{
    struct hy_rbnode_t *old_node;
    struct hy_rbnode_t *new_node;
    void *old_elem;
    void *new_elem;

    old_node = tree->get_rbnode(old_uobj);
    new_node = tree->get_rbnode(new_uobj);

    if (HY_RBNODE_GET_UOBJ(old_node) != old_uobj) {
        return HY_RBTREE_REPLACE_OLD_ERROR;
    }
    if (HY_RBNODE_GET_UOBJ(new_node) != NULL) {
        return HY_RBTREE_REPLACE_NEW_NONEMPTY;
    }

    old_elem = tree->get_rbelem(old_uobj);
    new_elem = tree->get_rbelem(new_uobj);

    if (tree->cmp_rbelem(old_elem, new_elem) != 0) {
        return HY_RBTREE_REPLACE_CMP_ERROR;
    }

    new_node->uobj = new_uobj;
    if (HY_RBNODE_GET_COLOR(old_node) == HY_RBNODE_RED) {
        HY_RBNODE_SET_RED(new_node);
    } else {
        HY_RBNODE_SET_BLACK(new_node);
    }
    old_node->uobj = NULL;

    new_node->parent = old_node->parent;
    if (old_node->parent->left == old_node) {
        old_node->parent->left = new_node;
    } else {
        old_node->parent->right = new_node;
    }

    new_node->left = old_node->left;
    old_node->left->parent = new_node;

    new_node->right = old_node->right;
    old_node->right->parent = new_node;

    if (old_node == tree->root) {
        tree->root = new_node;
    }

    return 0;
}

static unsigned int
hy_rbtree_check_recursion(struct hy_rbtree_t *tree,
        struct hy_rbnode_t *node, struct hy_rbnode_t **predecessor_node, int *result)
{
    unsigned int left_height;
    unsigned int right_height;

    if (node == &tree->nil) {
        return 1;
    }
    
    if (*result < 0) {
        return 0;
    }

    if (HY_RBNODE_GET_COLOR(node) == HY_RBNODE_RED) {
        if (HY_RBNODE_GET_COLOR(node->left) == HY_RBNODE_RED || 
                HY_RBNODE_GET_COLOR(node->right) == HY_RBNODE_RED) {
            *result = HY_RBTREE_CHECK_RED_ERROR;
            return 0;
        }
    }

    if (node->left != &tree->nil) {
        if (node->left->parent != node) {
            *result = HY_RBTREE_CHECK_PARENT_ERROR;
            return 0;
        }
    }
    if (node->right != &tree->nil) {
        if (node->right->parent != node) {
            *result = HY_RBTREE_CHECK_PARENT_ERROR;
            return 0;
        }
    }

    left_height = hy_rbtree_check_recursion(tree, node->left, predecessor_node, result);
    if (*result < 0) {
        return 0;
    }

    if (*predecessor_node != &tree->nil) {
        if (tree->cmp_rbelem(
                tree->get_rbelem(HY_RBNODE_GET_UOBJ(*predecessor_node)),
                tree->get_rbelem(HY_RBNODE_GET_UOBJ(node))) >= 0) {
            *result = HY_RBTREE_CHECK_BST_ERROR;
            return 0;
        }
    }
    *predecessor_node = node;

    right_height = hy_rbtree_check_recursion(tree, node->right, predecessor_node, result);
    if (*result < 0) {
        return 0;
    }

    if (left_height != right_height) {
        *result = HY_RBTREE_CHECK_HEIGHT_ERROR;
        return 0;
    }

    return left_height + ((HY_RBNODE_GET_COLOR(node) == HY_RBNODE_BLACK) ? 1 : 0);
}

int 
hy_rbtree_check(struct hy_rbtree_t *tree)
{
    struct hy_rbnode_t *predecessor_node;
    int result = 0;

    if (HY_RBNODE_GET_COLOR(&tree->nil) != HY_RBNODE_BLACK) {
        result = HY_RBTREE_CHECK_NIL_ERROR;
        return result;
    }

    if (tree->root == &tree->nil) {
        return result;
    }

    if (HY_RBNODE_GET_COLOR(tree->root) != HY_RBNODE_BLACK) {
        result = HY_RBTREE_CHECK_RBROOT_ERROR;
        return result;
    }

    predecessor_node = &tree->nil;
    hy_rbtree_check_recursion(tree, tree->root, &predecessor_node, &result);

    return result;
}

int
hy_rbtree_find(struct hy_rbtree_t *tree, void *elem, void **find_uobj)
{
    void *cur_elem;
    int cmp_result;
    
    struct hy_rbnode_t *cur_node = tree->root;

    *find_uobj = NULL;
    
    while (cur_node != &tree->nil) {
        cur_elem = tree->get_rbelem(HY_RBNODE_GET_UOBJ(cur_node));

        cmp_result = tree->cmp_rbelem(elem, cur_elem);
        if (cmp_result < 0) {
            cur_node = cur_node->left;
        }
        else if (cmp_result > 0) {
            cur_node = cur_node->right;
        }
        else {
            *find_uobj = HY_RBNODE_GET_UOBJ(cur_node);
            return 0;
        }
    }

    return HY_RBTREE_FIND_UOBJ_ERROR;
}
