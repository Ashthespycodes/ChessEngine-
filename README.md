# ChessEngine
ChessEngine using python bitboards implementing minimax and alpha beta pruning for move generation and DeepLearning concepts for evaluation function

## Project Vision

Most chess engines answer the question *“What is the best move?”*  
ChessSensei aims to answer *“Why is it best?”*

The platform is designed to:
- Analyze chess positions interactively
- Explain ideas, plans, and mistakes in natural language
- Adapt explanations to different skill levels
- Maintain strict correctness by grounding all explanations in engine analysis

---

## High-Level Architecture

The system follows a modular and scalable design with a clear separation of responsibilities:

1. **Chess Engine (Truth Layer)**  
   Performs objective position evaluation and search.

2. **Analysis Interpreter**  
   Converts raw engine output into structured, explainable data.

3. **LLM-Based Explanation Layer**  
   Translates structured analysis into human-readable explanations.

4. **Frontend Interface (Planned)**  
   Provides an interactive board and question-driven analysis experience.

---

## Development Roadmap

### Phase 1: Classical Chess Engine (Current Phase)

A custom chess engine implemented in **Python**, prioritizing clarity, correctness, and extensibility.

#### Engine Design
- **Board Representation**
  - Bitboards (64-bit integers per piece type)
  - Efficient move generation and state updates
- **Search Algorithm**
  - Minimax
  - Alpha-Beta Pruning
  - Iterative Deepening (planned)
- **Initial Evaluation Function**
  - Material balance
  - Piece-square tables
  - Basic king safety
  - Basic pawn structure evaluation

The goal of this phase is to establish a reliable classical engine that can later be enhanced with machine learning–based evaluation.

---

### Phase 2: Analysis API Layer

This layer bridges the chess engine and the AI explanation system.

Responsibilities include:
- Accepting board positions via FEN or move history
- Running engine analysis to a configurable depth
- Extracting structured insights such as:
  - Evaluation score
  - Best move
  - Alternative candidate moves
  - Tactical classification (blunder, mistake, inaccuracy)
  - Positional themes

Example output format:
```json
{
  "fen": "...",
  "evaluation": "+0.8",
  "best_move": "Nf3",
  "alternatives": ["d4", "Bc4"],
  "theme": "development advantage"
}
