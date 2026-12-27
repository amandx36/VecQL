# VecQl 
A C++ 23 hybrid SQL  and vector database  built from scratch  

## System Architecture {Version 01}

VecQL uses a layered, modular query-processing and storage architecture engineered in **C++23** for predictable latency, durability, and hybrid SQL + Vector execution.

```mermaid
%%{init: {
  'theme': 'base',
  'themeVariables': {
    'fontFamily': 'Inter, system-ui, -apple-system, sans-serif',
    'fontSize': '14px',
    'primaryColor': '#0F172A',
    'primaryTextColor': '#F8FAFC',
    'primaryBorderColor': '#334155',
    'lineColor': '#64748B',
    'secondaryColor': '#1E293B',
    'tertiaryColor': '#0B1120'
  }
}}%%

flowchart LR
    %% External Client
    Client(["<b>SQL / Vector Query</b><br/><i>Raw String</i>"]):::io

    subgraph Engine ["  VecQL Core Engine (C++23)  "]
        direction TB

        %% Top Pipeline: Query Compilation & Planning
        subgraph Pipeline ["Query Processing Pipeline"]
            direction LR
            Parser["<b>Parser</b><br/><i>Lexer & Syntax</i>"]:::compute
            
            subgraph Semantic ["Semantic & Planning"]
                direction LR
                Analyzer["<b>Analyzer</b><br/><i>Binder & Types</i>"]:::compute
                Planner["<b>Planner</b><br/><i>Logical Plan</i>"]:::compute
            end

            Optimizer["<b>Query Optimizer</b><br/><i>Cost & Rule Based</i>"]:::opt
        end

        %% Metadata
        Catalog[("<b>System Catalog</b><br/><i>Schemas & Metadata</i>")]:::meta

        %% Bottom Pipeline: Execution & Durability
        subgraph Runtime ["Execution & Storage Engine"]
            direction LR
            Disk[("<b>Persistent Storage</b><br/><i>Slotted Pages & WAL</i>")]:::storage
            
            subgraph Managers ["Subsystem Managers"]
                direction TB
                StorageMgr["<b>Storage Manager</b><br/><i>Buffer Pool & Pages</i>"]:::mgr
                RecoveryMgr["<b>Recovery Manager</b><br/><i>WAL & Crash Recovery</i>"]:::mgr
            end

            ExecEngine["<b>Execution Engine</b><br/><i>Vectorized / Volcano</i>"]:::exec
        end

        %% Query Flow Arrows
        Parser -->|"AST"| Analyzer
        Analyzer --> Planner
        Analyzer -.->|"Schema Lookup"| Catalog
        Planner -->|"Basic Plan"| Optimizer
        Optimizer -->|"Optimized Plan"| ExecEngine

        %% Runtime & Disk Arrows
        ExecEngine -->|"Page Access"| StorageMgr
        ExecEngine -->|"Write-Ahead Log"| RecoveryMgr
        StorageMgr <-->|"Read / Write"| Disk
        RecoveryMgr -->|"Flush / Redo"| Disk
    end

    %% Output
    Output(["<b>Query Result</b><br/><i>Tuples / Scores</i>"]):::io

    %% External Connections
    Client -->|"string"| Parser
    ExecEngine -->|"o/p"| Output

    %% Enterprise Color Palette
    classDef io fill:#0F172A,stroke:#38BDF8,stroke-width:2px,color:#F8FAFC;
    classDef compute fill:#1E293B,stroke:#60A5FA,stroke-width:1.5px,color:#F8FAFC;
    classDef opt fill:#1E1B4B,stroke:#A78BFA,stroke-width:2px,color:#F5F3FF;
    classDef exec fill:#064E3B,stroke:#34D399,stroke-width:2px,color:#ECFDF5;
    classDef mgr fill:#1E293B,stroke:#FBBF24,stroke-width:1.5px,color:#FEF3C7;
    classDef meta fill:#312E81,stroke:#818CF8,stroke-width:2px,color:#EEF2FF;
    classDef storage fill:#450A0A,stroke:#F87171,stroke-width:2px,color:#FEF2F2;

    style Engine fill:#0B1120,stroke:#334155,stroke-width:2px,color:#E2E8F0,rx:12,ry:12
    style Pipeline fill:#0F172A,stroke:#1E293B,stroke-width:1px,color:#94A3B8,rx:8,ry:8
    style Semantic fill:#162032,stroke:#334155,stroke-width:1px,stroke-dasharray: 4 4,color:#CBD5E1,rx:6,ry:6
    style Runtime fill:#0F172A,stroke:#1E293B,stroke-width:1px,color:#94A3B8,rx:8,ry:8
    style Managers fill:none,stroke:none
```
## Important  BreakPoints 

Quick breakdown of the non-obvious internals that power **VecQL**:

* **AST (Abstract Syntax Tree):** Raw SQL strings cannot be executed directly. The **Parser** breaks the query string into a structured tree (`AST`) so the engine knows exactly what tables, columns, and filters are requested.
* **Catalog vs. Persistent Data:** **Persistent Storage** holds the actual row data. The **System Catalog** only holds *metadata* (table schemas, column types, and vector dimensions) so the **Analyzer** can validate queries without scanning the whole disk.
* **Logical Plan vs. Physical Plan:** The **Planner** builds a *what-to-do* blueprint (Basic/Logical Plan). The **Query Optimizer** turns it into the *fastest-way-to-do-it* blueprint (e.g., picking an index scan over a full table scan) before handing it to the **Execution Engine**.
* **Slotted Pages (4 KB):** Disk I/O happens in fixed-size blocks (pages), not single rows. Each page keeps a lightweight **slot array** at the start that points to variable-length tuples, giving **O(1)** lookups and safe compaction without breaking Record IDs.
* **Buffer Pool (Memory Layer):** The **Storage Manager** avoids hitting the hard disk on every read/write by caching active pages in RAM frames, flushing dirty pages back only when needed.
* **WAL (Write-Ahead Logging):** Before any data page is modified on disk, the **Recovery Manager** appends the change to a sequential log file (**WAL**). If the engine crashes mid-query, it replays the log on restart to stay consistent and durable.
* **Hybrid SQL + Vector Flow:** Unlike standard relational DBs, VecQL treats vector embeddings as first-class fields alongside SQL columns, allowing the execution engine to filter metadata and rank vector similarity in the same pipeline.


##  Buffer Pool & Disk Manager HLD

When the **Execution Engine** requests a record by `(page_id, slot_id)`—for example `(2, 5)` or `(6, 1)`—the **Buffer Pool Manager** checks whether the page is already cached in RAM before falling back to the **Disk Manager** on persistent storage.

```mermaid
%%{init: {
  'theme': 'base',
  'themeVariables': {
    'fontFamily': 'Inter, system-ui, -apple-system, sans-serif',
    'fontSize': '14px',
    'primaryColor': '#0F172A',
    'primaryTextColor': '#F8FAFC',
    'primaryBorderColor': '#334155',
    'lineColor': '#64748B',
    'secondaryColor': '#1E293B',
    'tertiaryColor': '#0B1120'
  }
}}%%

flowchart LR
    Exec(["<b>Execution Engine</b><br/><i>Request (page_id, slot_id)</i>"]):::exec

    subgraph Memory ["  Memory Layer (RAM) — Buffer Pool Manager  "]
        direction TB
        PageTable["<b>Page Table / Directory</b><br/><i>Maps page_id → frame_ptr</i>"]:::compute
        Frames["<b>Buffer Pool Frames</b><br/><i>Cached Pages: [2] [4] [6]</i>"]:::mgr
        SlottedPage["<b>Slotted Page Layout</b><br/><i>Header | Slot Array → Tuple</i>"]:::meta
    end

    subgraph DiskLayer ["  Persistent Storage — Disk Manager  "]
        direction TB
        DiskDir["<b>Disk Page Directory</b><br/><i>Maps page_id → offset pointer</i>"]:::storage
        DiskPage["<b>Raw Data File (.db)</b><br/><i>Page 6 (512B / 4KB block)</i>"]:::storage
    end

    Output(["<b>Output Data</b><br/><i>Returned Tuple</i>"]):::io

    %% Flow
    Exec -->|"1. Lookup (2, 5) or (6, 1)"| PageTable
    PageTable -->|"Cache HIT (Present)<br/>e.g. Page 2"| Frames
    Frames --> SlottedPage
    SlottedPage -->|"Extract Slot 5"| Output

    PageTable -.->|"Cache MISS (Absent)<br/>e.g. Page 6"| DiskDir
    DiskDir -->|"Seek via pointer"| DiskPage
    DiskPage -->|"2. Load & save in frame"| Frames

    %% Styling
    classDef io fill:#0F172A,stroke:#38BDF8,stroke-width:2px,color:#F8FAFC;
    classDef exec fill:#064E3B,stroke:#34D399,stroke-width:2px,color:#ECFDF5;
    classDef compute fill:#1E293B,stroke:#60A5FA,stroke-width:1.5px,color:#F8FAFC;
    classDef mgr fill:#1E293B,stroke:#FBBF24,stroke-width:1.5px,color:#FEF3C7;
    classDef meta fill:#312E81,stroke:#818CF8,stroke-width:2px,color:#EEF2FF;
    classDef storage fill:#450A0A,stroke:#F87171,stroke-width:2px,color:#FEF2F2;

    style Memory fill:#0B1120,stroke:#334155,stroke-width:2px,color:#E2E8F0,rx:12,ry:12
    style DiskLayer fill:#160B0B,stroke:#7F1D1D,stroke-width:2px,color:#FCA5A5,rx:12,ry:12
```
## Field component

`Field` stores one value at a time in a union. For string fields, the union
stores a pointer to a `char` array owned by the `Field`. Its destructor frees
that array, while its copy constructor and assignment operator make independent
copies so fields do not share or double-delete the same string. Reading NULL
or using a getter for the wrong type throws `std::logic_error`. Comparing NULL
throws `std::logic_error`; comparing different types throws
`std::invalid_argument`. Booleans sort as `false < true`, and strings compare
lexicographically.

The serialized field is a six-byte header followed by the payload:

| Bytes | Encoding |
| --- | --- |
| 1 | Type code: integer `1`, boolean `2`, double `3`, string `4` |
| 1 | NULL flag: `0` or `1` |
| 4 | Payload byte count, unsigned 32-bit little-endian |
| 0 or more | Value payload |

NULL fields have a zero payload length. Integers use four-byte signed
two's-complement little-endian encoding, booleans use one byte (`0` or `1`),
doubles use eight-byte IEEE-754 binary64 little-endian encoding, and strings
use their exact bytes with no terminator. This format avoids native-endian
`memcpy` serialization. The implementation intentionally requires a 32-bit
`int` and IEEE-754 binary64 `double`; other representations fail at compile
time rather than silently producing incompatible files. `deserialize_field`
accepts exactly one complete field and rejects truncation, invalid encodings,
and trailing bytes.

## Tuple component

A `Tuple` represents an ordered collection of `Field` values together with
lightweight record metadata. It provides the foundation for storing SQL rows
and vector-associated fields inside slotted database pages.

```cpp
class Tuple {
public:
    Tuple(std::vector<Field> fields);

    bool get_is_deleted();
    int get_tuple_size();
    std::vector<Field> get_tuple_fields();

    void print_tuple();
    void mark_as_deleted();

    void serialize_tuple(char* buffer);
    void deserialize_tuple(const char* buffer, std::size_t capacity);
};
```

Each tuple stores its deletion state and size before the serialized fields:

```text
| is_deleted | size | Field 1 | Field 2 | ... | Field N |
```

Tuples can be created, inspected, deleted, and serialized directly:

```cpp
std::vector<Field> fields {
    Field(FieldType::TYPE_INT, 42),
    Field(FieldType::TYPE_STRING, "vecql")
};

Tuple tuple(fields);

tuple.print_tuple();

char buffer[256];
tuple.serialize_tuple(buffer);

Tuple restored({});
restored.deserialize_tuple(buffer, sizeof(buffer));
```

dd
Build and run the standalone tests with:

```sh
cmake -S . -B build
cmake --build build
./build/vecql_field_demo
```

Run the small demonstration executable with:
