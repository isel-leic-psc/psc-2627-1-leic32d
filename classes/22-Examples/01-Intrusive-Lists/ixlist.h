#ifndef IXLIST_H
#define IXLIST_H

#include <stddef.h> /* for offsetof */

#define containerof(PTR, TYPE, FIELD) \
	((TYPE *)(((char*)(PTR)) - offsetof(TYPE, FIELD)))

struct ixnode {
	struct ixnode * next;
	struct ixnode * prev;
};

typedef struct ixnode ixnode;
typedef ixnode ixlist;

void ixlist_init(ixlist * list);

bool ixlist_isEmpty(ixlist * list);

void ixlist_insertAfter(ixnode * refNode, ixnode * newNode);

void ixlist_insertBefore(ixnode * refNode, ixnode * newNode);

void ixlist_remove(ixnode * node);

#define ixlist_addFirst ixlist_insertAfter

#define ixlist_addLast ixlist_insertBefore

#endif
