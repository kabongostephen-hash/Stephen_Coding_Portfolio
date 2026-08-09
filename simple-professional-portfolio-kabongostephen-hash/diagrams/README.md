# Diagram or Visualization
System Dataflow Diagram
Below is the structural flow diagram for transaction handling, validation, and graph updating within the BroBank ADT:


## Diagram Explanation
---


The diagram illustrates the strict isolation of state changes within BroBank:

Transactions must pass through the FIFO Pending Queue.

Validation checks for negative amounts, invalid account IDs, and overdrafts before any balance modification occurs.

Only validated transactions proceed to modify balances, push to the Undo Stack, and add edges to the Adjacency Graph.

Unreachable graph nodes or empty queues fail safely without state corruption.




## Diagram Link
markdown
     ![BroBank Architecture](BroBank_arch_Png.png)
     

