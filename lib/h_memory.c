#include "h_memory.h"

typedef struct nodeheader {
  bool free;
  size_t total_size;
  size_t usr_data_size;
  size_t req_usr_size;
} NodeHeader;

typedef struct mnode {
  struct nodeheader header;
  struct mnode *next;
} MemoryNode;

MemoryNode *global_memory_head = NULL;

static const size_t ALIGN = alignof(max_align_t);
_Static_assert((ALIGN & (ALIGN - 1)) == 0, "ALIGN must be power of two");

static inline size_t align_up(size_t n, size_t a) {
  return (n + a - 1) & ~(a - 1);
}

static inline size_t round_up_to_page(size_t n, size_t pagesz) {
  return ((n + pagesz - 1) / pagesz) * pagesz;
}

void *node_payload(MemoryNode *n) {
  return (char *)n + align_up(sizeof(MemoryNode), ALIGN);
}

MemoryNode *_Nullable init_memory_node(size_t size) {
  long pagesz = sysconf(_SC_PAGESIZE);
  size_t hdr_sz_aligned = align_up(sizeof(MemoryNode), ALIGN);
  size_t payload_sz = (size > sizeof(MemoryNode)) ? (size - hdr_sz_aligned) : 0;
  payload_sz = align_up(payload_sz, ALIGN);
  size_t map_len =
      round_up_to_page(hdr_sz_aligned + payload_sz, (size_t)pagesz);
  void *mem = mmap(NULL, map_len, PROT_READ | PROT_WRITE,
                   MAP_ANONYMOUS | MAP_PRIVATE, -1, 0);
  if (mem == MAP_FAILED) {
    return NULL;
  }
  MemoryNode *node = (MemoryNode *)mem;
  node->header.free = true;
  node->header.total_size = map_len;
  node->header.usr_data_size = map_len - hdr_sz_aligned;
  node->header.req_usr_size = payload_sz;
  node->next = NULL;

  return node;
}

MemoryNode *_Nullable find_mem_node(size_t size) {
  MemoryNode *current = global_memory_head;
  while (current) {
    if (current->header.free && current->header.usr_data_size >= size) {
      return current;
    }
    current = current->next;
  }
  return NULL;
}

void add_node(MemoryNode *_Nonnull newnode) {
  if (!newnode)
    return;

  if (!global_memory_head) {
    global_memory_head = newnode;
    return;
  }
  MemoryNode *current = global_memory_head;
  while (current->next != NULL) {
    current = current->next;
  }
  current->next = newnode;
}

MemoryNode *_Nullable find_node_from_usr_ptr(void *p) {
  if (!p) {
    return NULL;
  }
  size_t hdr_sz_aligned = align_up(sizeof(MemoryNode), ALIGN);
  char *payload = (char *)p;
  MemoryNode *current = global_memory_head;
  while (current) {
    if (current == (MemoryNode *)(payload - hdr_sz_aligned)) {
      if (node_payload(current) == p) {
        return current;
      }
      return NULL;
    }
    current = current->next;
  }
  return NULL;
}

void *_Nullable malloc(size_t size) {
  size_t usr_size = align_up(size, ALIGN);
  size_t total_size = sizeof(MemoryNode) + usr_size;
  MemoryNode *available = NULL;
  if (!global_memory_head) {
    global_memory_head = init_memory_node(total_size);
    available = global_memory_head;
  }
  if (!available) {
    available = find_mem_node(usr_size);
  }
  if (!available) {
    available = init_memory_node(total_size);
    add_node(available);
  }
  if (!available) {
    return NULL;
  }
  available->header.free = false;
  return node_payload(available);
}

void free(void *_Nullable p) {
  if (!p)
    return;
  MemoryNode *node = find_node_from_usr_ptr(p);
  if (!node) {
    return;
  }
  node->header.free = true;
}

void *_Nullable calloc(size_t n, size_t size) {
  debug_log("not implemented\n");
  return NULL;
}
void *_Nullable realloc(void *_Nullable p, size_t size) {
  debug_log("not implemented\n");
  return NULL;
}
void *_Nullable reallocarray(void *_Nullable p, size_t n, size_t size) {
  debug_log("not implemented\n");
  return NULL;
}
