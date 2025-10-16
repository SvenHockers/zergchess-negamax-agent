# zergchess-negamax-agent
ZergChess Negamax is an AI agent developed for the Intelligent Search &amp; Games competition, built on a Negamax search with Alpha–Beta pruning. Alongside the core engine, the project includes evaluation heuristics and visualization tools to analyze decision-making, test strategies, and showcase competitive play in Zerg Chess.


### Coding Guidelines for Self

**Classes:** CamelCase <br/>
**Pointers:** ptrVariableName <br/>
**Variables:** variableName <br/>
**Constants:** CONSTANT <br/>
**Functions/Methods:** camelCase <br/>
**Namespaces:** lowercase <br/>
**Member Variables:** mVariableName <br/>
**Global Variables:** gVariableName <br/>
**Enums:** PascalCase for type, ENUM_VALUE for members <br/>
**Files:** lowercase_with_underscores <br/>

### Bot Architecture

```mermaid
flowchart TD
  subgraph Bot
    BOT[Bot::getSearchResult]
  end

  subgraph Search
    NM[Search::negamaxSearchTT]
    ORD[Ordering]
    MVG[MoveGen::generateMoves]
    EVAL[EvaluatorFn - pluggable]
  end

  subgraph Tables
    TT[TranspositionTable]
    BOOK[OpeningBook - optional]
    ZOB[ZobristHasher]
  end

  subgraph Heuristics
    E1[EvaluateWhiteDefence]
    E2[EvaluateExponentialLandscape]
    E3[EvaluateSumOfPieces]
  end

  subgraph Core_API["Core API layer - abstraction"]
    API[Core API]
  end

  subgraph Core_Engine["core/ - hidden behind API"]
    GS[GameState]
    MV[Move]
    ATK[Attacks/Board constants]
  end

  BOT --> NM
  NM --> ORD
  NM --> MVG
  NM --> EVAL
  NM --> TT
  NM --> BOOK

  EVAL --> E1
  EVAL --> E2
  EVAL --> E3

  TT --> ZOB

  %% All bot->core interactions go through the Core API abstraction
  BOT --> API
  MVG --> API
  EVAL --> API
  TT --> API
  BOOK --> API
  ZOB --> API

  API --> GS
  API --> MV
  API --> ATK

  %% Bot-local bitboards utility ties into core data via API
  MVG -->|bitboards| BB[Bitboards - bot]
  BB --> API
```

- **Orchestration**: `Bot` configures limits, toggles `OpeningBook`, and starts `negamax`.
- **Search**: `negamaxSearchTT` uses `MoveGen`, `Ordering`, a pluggable `EvaluatorFn`, `TranspositionTable`, and optional `OpeningBook`.
- **Heuristics**: Multiple evaluators exist and are injected via function pointer.
- **Tables**: `TranspositionTable` (with `ZobristHasher`) and `OpeningBook` support search speed and opening play.
- **Core boundary**: All interactions with `core/` are via a single "Core API" abstraction; implementation details are intentionally omitted here.


### Pseudocode

```
AlphaBeta: 
  init: state, depth, alpha, beta, TT
  start:
    hash <- getHash(state)
    if TT.exists(hash):
      entry <- TT.get(hash)
      if entry.depth >= depth:
        checkBound(entry) -> return entry.score

    elif depth = 0:
      return -> Heuritsic(state)
      
    else:
      moves <- generateMoves(state)
      for move in moves:
        newState <- state.applyMove(move)
        score <- -AlphaBeta(newState, depth-1, -beta, -alpha, TT)
        if score > bestScore:
          bestScore <- score
          bestMove <- move
        if alpha >= beta:
          prune
    updateTT(score, bestMove)
```