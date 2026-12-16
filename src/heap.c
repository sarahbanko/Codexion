#include "codexion.h"

int has_priority(t_request *request1, t_request *request2, char *scheduler)
{
    if (strcmp(scheduler, "edf") == 0)
    {
        if (request2->deadline != request1->deadline)
            return (request1->deadline < request2->deadline);
        return (request1->arrival < request2->arrival);
    }
    else if (strcmp(scheduler, "fifo") == 0)
        return (request1->arrival < request2->arrival);
    return (0);
}

int heap_push(t_request *request, t_heap *heap, char *scheduler)
{
    int i;
    int parent;
    t_request temp;

    if (heap->size_request == 2)
        return (0);
    // crio a request
    heap->array[heap->size_request] = *request;
    heap->size_request += 1;
    i = heap->size_request - 1;
    if (i > 0)
    {
        parent = (i - 1) / 2;
        if (has_priority(&heap->array[i], &heap->array[parent], scheduler))
        {
            temp = heap->array[parent];
            heap->array[parent] = heap->array[i];
            heap->array[i] = temp;
        }
    }
    return (1); 
}
// para ver qual o elemento de maior prioridade
t_request *heap_peek(t_heap *heap)
{
    if (heap->size_request == 0)
        return (NULL);
    return (&heap->array[0]);
}

int heap_pop(t_heap *heap)
{
    if (heap->size_request == 0)
        return (0);
    heap->array[0] = heap->array[heap->size_request - 1];
    heap->size_request -= 1;
    return (1);
}
