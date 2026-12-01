# DSA_2 Assignment: AVL Tree Insertion & Rebalancing (`44`)

## Problem Statement
1. Generate an AVL tree from the elements:
   `40, 30, 50, 20, 60, 35, 45, 46, 41, 70`
2. Insert element `44`.
3. Check if the tree becomes imbalance and correct the imbalance using rotations.

---

## Flowchart

flowchart TD
    A([Start: insertAVL node, key]) --> B{node == nullptr?}
    B -- Yes --> C[Create new Node with key, height = 1]
    C --> Z([Return new node])

    B -- No --> D{key < node.key?}
    D -- Yes --> E[node.left = insertAVL node.left, key]
    D -- No --> F{key > node.key?}
    F -- Yes --> G[node.right = insertAVL node.right, key]
    F -- No --> Z

    E --> H[Update node.height]
    G --> H
    H --> I[Compute BF = height left - height right]

    I --> J{BF > 1 and key < node.left.key?}
    J -- Yes --> K[Right Rotation LL at node]
    K --> Z

    J -- No --> L{BF < -1 and key > node.right.key?}
    L -- Yes --> M[Left Rotation RR at node]
    M --> Z

    L -- No --> N{BF > 1 and key > node.left.key?}
    N -- Yes --> O[Left-Right Rotation LR: rotateLeft node.left, then rotateRight node]
    O --> Z

    N -- No --> P{BF < -1 and key < node.right.key?}
    P -- Yes --> Q[Right-Left Rotation RL: rotateRight node.right, then rotateLeft node]
    Q --> Z

    P -- No --> Z
```

---

## Step-by-Step Explanation



1. **Initial Tree:** Inserting `40, 30, 50, 20, 60, 35, 45, 46, 41, 70` builds a balanced AVL tree with root `40` ($\text{BF} \in \{-1, 0, 1\}$ at every node).
2. **Insert `44`:** Traverses `40 -> 50 -> 45 -> 41` and attaches as the **right child of `41`**.
3. **Imbalance Detected:**
   - `41` gets height `2` 
   - `45` gets height `3` 
   - `50` gets height `4` 
   - `40` gets height `5` (imbalanced)
4. **Right-Left (RL) Rotation at `40`:**
   - `40` has (right-heavy) and its right child `50` has {BF} (left-heavy), so it is an **RL case**.
   - **Right rotation at `50`:** `45` moves up above `50`, and `46` becomes `50`'s left child.
   - **Left rotation at `40`:** `45` becomes the new root, `40` becomes `45`'s left child, and `41` (with child `44`) becomes `40`'s right child.

---

## Visual Tree Diagrams

### Before Inserting `44`
```text
                40 (BF = 0)
               /           \
       30 (BF = 0)       50 (BF = -1)
       /       \         /         \
  20 (BF=0) 35 (BF=0) 45 (BF=0)  60 (BF = -1)
                       /    \          \
                 41 (BF=0) 46 (BF=0) 70 (BF = 0)
```

### After Inserting `44` & Rebalancing (RL Rotation -> New Root `45`)
```text
                     45 (BF = 0)
                   /           \
           40 (BF = 0)       50 (BF = -1)
           /         \       /         \
     30 (BF=0)  41 (BF=-1) 46 (BF=0) 60 (BF = -1)
     /       \        \                    \
20 (BF=0) 35 (BF=0) 44 (BF=0)          70 (BF = 0)
```

