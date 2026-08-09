#include <string.h>
#include "brobank.h"
void brobank_init(BroBank *bank, int account_count) {
    if (bank == NULL || account_count <= 0 || account_count > BROBANK_MAX_ACCOUNTS) {
        return;
    }
    memset(bank, 0, sizeof *bank);
    bank->account_count = account_count;
    bank->p_rear = -1;
    bank->undo_top = -1;

    //if (!bank) return; memset(bank, 0, sizeof *bank); bank->account_count = account_count; bank->p_rear = -1; bank->undo_top = -1;
}
int brobankSubmit(BroBank *bank, Transaction tx) { /* TODO: validate and enqueue transaction. */
if (bank == NULL || bank->p_count >= CAPACITY) {
        return 0; /* Queue full or NULL bank */
    }

    bank->p_rear = (bank->p_rear + 1) % CAPACITY;
    bank->pending[bank->p_rear] = tx;
    bank->p_count++;

    return 1; 

 }
int brobankProcessNext(BroBank *bank) { /* TODO: dequeue, validate, update balances, push successful undo. */ 
if (bank == NULL || bank->p_count <= 0) {
        return 0; /* Queue empty */
    }

    /* Grab front transaction */
    Transaction tx = bank->pending[bank->p_front];

    /* Dequeue first */
    bank->p_front = (bank->p_front + 1) % CAPACITY;
    bank->p_count--;

    /* Validate transaction parameters */
    int valid = 0;
    if (tx.type == TX_DEPOSIT) {//fsm
        if (tx.to >= 0 && tx.to < bank->account_count && tx.amount >= 0.0) {
            valid = 1;
        }
    } else if (tx.type == TX_WITHDRAW) {
        if (tx.from >= 0 && tx.from < bank->account_count && 
            tx.amount > 0.0 && bank->balances[tx.from] >= tx.amount) {
            valid = 1;
        }
    } else if (tx.type == TX_TRANSFER) {
        if (tx.from >= 0 && tx.from < bank->account_count &&
            tx.to >= 0 && tx.to < bank->account_count &&
            tx.amount > 0.0 && bank->balances[tx.from] >= tx.amount) {
            valid = 1;
        }
    }

    /* If validation fails, discard transaction without modifying state */
    if (!valid) {
        return 0;
    }

    /* Execute transaction */
    if (tx.type == TX_DEPOSIT) {
        bank->balances[tx.to] += tx.amount;
    } else if (tx.type == TX_WITHDRAW) {
        bank->balances[tx.from] -= tx.amount;
    } else if (tx.type == TX_TRANSFER) {
        bank->balances[tx.from] -= tx.amount;
        bank->balances[tx.to] += tx.amount;
        bank->graph[tx.from][tx.to] = 1; /* Record transfer connection in graph */
    }

    /* Push successful transaction onto undo stack */
    if (bank->undo_top + 1 < CAPACITY) {
        bank->undo_top++;
        bank->undo[bank->undo_top] = tx;
    }

    return 1;

 }
int brobankUndo(BroBank *bank) { /* TODO: reverse most recent successful transaction. */ 
if (bank == NULL || bank->undo_top < 0) {
        return 0; /* Stack empty */
    }

    Transaction tx = bank->undo[bank->undo_top];
    bank->undo_top--;

    /* Reverse the exact balance changes */
    if (tx.type == TX_DEPOSIT) {
        bank->balances[tx.to] -= tx.amount;
    } else if (tx.type == TX_WITHDRAW) {
        bank->balances[tx.from] += tx.amount;
    } else if (tx.type == TX_TRANSFER) {
        bank->balances[tx.from] += tx.amount;
        bank->balances[tx.to] -= tx.amount;
    }

    return 1;

}
int brobankBFS(const BroBank *bank, int source, int destination) { /* TODO: fewest transfer edges. */
if (bank == NULL || 
        source < 0 || source >= bank->account_count ||
        destination < 0 || destination >= bank->account_count) {
        return -1;
    }

    if (source == destination) {
        return 0;
    }

    int dist[BROBANK_MAX_ACCOUNTS];
    for (int i = 0; i < BROBANK_MAX_ACCOUNTS; i++) {
        dist[i] = -1;
    }

    int queue[BROBANK_MAX_ACCOUNTS];
    int q_front = 0, q_rear = 0;

    queue[q_rear++] = source;
    dist[source] = 0;

    while (q_front < q_rear) {
        int u = queue[q_front++];

        if (u == destination) {
            return dist[u];
        }

        for (int v = 0; v < bank->account_count; v++) {
            if (bank->graph[u][v] && dist[v] == -1) {
                dist[v] = dist[u] + 1;
                queue[q_rear++] = v;
            }
        }
    }

   

return -1; }
int brobankDFS(const BroBank *bank, int source, int destination) { /* TODO: reachability. */ 
if (bank == NULL || 
        source < 0 || source >= bank->account_count ||
        destination < 0 || destination >= bank->account_count) {
        return 0;
    }

    if (source == destination) {
        return 1;
    }

    int visited[BROBANK_MAX_ACCOUNTS] = {0};
    int stack[BROBANK_MAX_ACCOUNTS];
    int s_top = -1;

    s_top++;
    stack[s_top] = source;
    visited[source] = 1;

    while (s_top >= 0) {
        int u = stack[s_top--];

        if (u == destination) {
            return 1;
        }

        for (int v = 0; v < bank->account_count; v++) {
            if (bank->graph[u][v] && !visited[v]) {
                visited[v] = 1;
                stack[++s_top] = v;
            }
        }
    }

    return 0; /* Route does not exist */


 }
 