# hyrbtree

[English](../README.md) | -**中文**-

[![](https://img.shields.io/badge/License-MIT-green.svg)](LICENSE)
[![](https://img.shields.io/badge/dependencies-none-brightgreen.svg)](#)

## *简介*
`hyrbtree` 是采用 `C` 实现的红黑树. 它独立,核心完整且自带属性校验

## *特征*
* 属性校验: 红黑树实现的正确性不依托思考,设计与推演. 而是可由静态的红黑树属性校验函数进行判定
* 投入产出: 最小信息收集下即可交付一颗自平衡二叉查找树. 用户无需感知二叉树的自平衡操作
* 外部依赖: 仅依赖 `stdint.h` 与 `stddef.h` 表达字长与 `NULL` 关键字

## *快速上手*

### 第一步 - 定义您的对象
```C
struct uobj_t
{
    int rbelem;                 // 对象元素
    struct hy_rbnode_t rbnode;  // 红黑节点

    // ...
};
```

### 第二步 - 必要的信息收集
```C
struct hy_rbnode_t
*uobj_get_rbnode(void *uobj)    // 获取红黑节点
{
    return &((struct uobj_t *)uobj)->rbnode;
}

void
*uobj_get_rbelem(void *uobj)    // 获取对象元素
{
    return &((struct uobj_t *)uobj)->rbelem;
}

int
uobj_cmp_rbelem(void *rbelem1, void *rbelem2)   // 比较对象元素
{
    if (*(int *)rbelem1 < *(int *)rbelem2) {
        return -1;                              // 返回负数 - 插入左子叶
    }
    else if (*(int *)rbelem1 > *(int *)rbelem2) {
        return 1;                               // 返回正数 - 插入右子叶
    }
    return 0;                                   // 元素相等
}
```

### 第三步 - 调库使用 (详细见 sample/api_preview)
```C
int main(void)
{
    int ret;
    struct uobj_t *exist_uobj;
    struct uobj_t *find_uobj;
    int find_elem;
    
    // 零初始化
    struct uobj_t uobj1 = {0};
    struct uobj_t uobj2 = {0};
    struct hy_rbtree_t rbtree = {0};

    // 初始化树
    ret = hy_rbtree_init(&rbtree, uobj_get_rbnode, uobj_get_rbelem, uobj_cmp_rbelem);

    // 插入节点
    uobj1.rbelem = 1;
    ret = hy_rbtree_insert(&rbtree, &uobj1, (void **)&exist_uobj);
    
    // 查找节点
    find_elem = 1;
    ret = hy_rbtree_find(&rbtree, &find_elem, (void **)&find_uobj);

    // 替换节点
    uobj2.rbelem = 1;
    ret = hy_rbtree_replace(&rbtree, &uobj1, &uobj2);

    // 检查属性
    ret = hy_rbtree_check(&rbtree);

    // 删除节点
    ret = hy_rbtree_delete(&rbtree, &uobj2);
}
```

## *扩展*

### 一个对象.三个索引.三种类型.三种比较.
```C
struct uobj_t
{
    char name[20];                      // 对象元素1 - 名字
    struct hy_rbnode_t name_rbnode;     // 红黑节点1 - 名字

    int age;                            // 对象元素2 - 年龄
    struct hy_rbnode_t age_rbnode;      // 红黑节点2 - 年龄

    float height;                       // 对象元素3 - 身高
    struct hy_rbnode_t height_rbnode;   // 红黑节点3 - 身高

    // ...
};

struct hy_rbnode_t
*uobj_get_name_rbnode(void *node)               // 获取红黑节点1 - 名字
{
    return &((struct uobj_t *)node)->name_rbnode;
}

void
*uobj_get_name(void *node)                      // 获取对象元素1 - 名字
{
    return &((struct uobj_t *)node)->name;
}

int
uobj_cmp_name(void *rbelem1, void *rbelem2)     // 比较对象元素1 - 名字
{
    return strcmp((char *)rbelem1, (char *)rbelem2);
}

// ...
```

### 定制查找函数 - (路径:samples/custom_search)
```C
int
find_nearby_uobj(struct hy_rbtree_t *tree, void *elem, void **nearby_uobj)
{
    void *cur_elem;
    int cmp_result;
    
    // 从根节点开始
    struct hy_rbnode_t *cur_node = tree->root;

    // 默认返回 NULL
    *nearby_uobj = NULL;
    
    // 空节点判定
    while (cur_node != &tree->nil) {

        // HY_RBNODE_GET_UOBJ(cur_node) - 获取当前对象
        *nearby_uobj = HY_RBNODE_GET_UOBJ(cur_node);

        // tree->get_rbelem(...) - 获取当前元素
        cur_elem = tree->get_rbelem(*nearby_uobj);

        // tree->cmp_rbelem(...) - 进行元素比较
        cmp_result = tree->cmp_rbelem(elem, cur_elem);

        // 判定比较结果
        if (cmp_result < 0) {
            cur_node = cur_node->left;
        }
        else if (cmp_result > 0) {
            cur_node = cur_node->right;
        }
        else {
            break;
        }
    }

    return 0;
}
```

## *注意事项*

### 本库存在以下取舍.请在使用中留意

1. 不检查形参的未定义行为
    * 思考: `NULL` 指针与脏数据检查的投产比偏低
    * **行为: 在声明阶段保证 `rbtree` `rbnode` 零初始化**

2. 不清理库运行时的脏数据
    * 思考: 用户应当在红黑树上关注树节点而非在用户对象上关注树节点
    * **行为: 不在用户对象上访问红黑节点**

### 本库建议在以下约束条件下作业

1. 采用标准方式访问库成员
    * 原由: 库的部分成员具备多重语义.
    * 建议: **在扩展与示例中了解访问库成员的标准方式**

### 本库存在以下错误返回值.请在使用中留意

| 错误码 | 说明 | 备注 |
| :-: | :-: | :-: |
| -1 | 根节点非空 | 树对象未初始化 |
| -2 | 插入元素已存在 | `*exist_uobj` 返回树上已有的对象 |
| -3 | 待插入节点非空 | 待插入对象未初始化 |
| -4 | 待删除对象不属于此树 | 树对象可能错误 |
| -5 | 旧对象不属于此树 | 树对象可能错误 |
| -6 | 新对象节点非空 | 新对象未初始化 |
| -7 | 新旧元素不相等 | 替换只允许同键对象 |
| -8 | 根节点非黑 | 违反"根为黑" |
| -9 | 哨兵节点非黑 | 违反"叶为黑" |
| -10 | 红节点存在红子节点 | 违反"红不相邻" |
| -11 | 父子指针不一致 | 节点链被外部破坏 |
| -12 | 中序遍历非严格递增 | 违反"二叉查找树有序性" |
| -13 | 左右子树黑高不等 | 违反"黑高一致" |
| -14 | 未找到目标元素 | `*find_uobj` 为 `NULL` |

## *许可协议*
本项目采用 [MIT License](../LICENSE) 许可协议
