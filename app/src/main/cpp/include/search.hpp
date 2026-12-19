#pragma once
// Classic alpha-beta chess engine on top of the ca:: rules core.
#include "chess.hpp"
#include <atomic>
#include <cstdint>
#include <functional>
#include <string>
#include <vector>

namespace ca {

uint64_t zobristHash(const Position& p);
// Incremental hash update for a legal move (before -> after).
uint64_t zobristAfter(const Position& before, const Move& m, const Position& after, uint64_t hashBefore);
// Static evaluation in centipawns from the side to move's point of view.
int evaluate(const Position& p);

struct SearchLimits {
    int maxDepth = 64;          // hard depth cap
    int64_t movetimeMs = 0;     // >0: fixed time for this move
    int64_t wtime = -1, btime = -1, winc = 0, binc = 0;
    int movesToGo = 0;
    uint64_t maxNodes = 0;      // 0 = unlimited
    bool infinite = false;      // search until stop() (or maxDepth)
};

struct ClassicResult {
    bool hasMove = false;
    Move move{};
    int score = 0;              // centipawns (side to move), or mate score
    int depth = 0;
    uint64_t nodes = 0;
    int64_t timeMs = 0;
    std::vector<Move> pv;
};

class Searcher {
public:
    static constexpr int MAX_PLY = 128;
    using InfoCallback = std::function<void(const std::string&)>;

    explicit Searcher(int hashMB = 16);
    void setHashMB(int mb);
    void clear();                               // new game: clears TT + heuristics
    void stop() { stopFlag_.store(true); }
    // gameHistory: hashes of positions that occurred earlier in the game (for repetition).
    ClassicResult search(const Position& root, const SearchLimits& limits,
                         const std::vector<uint64_t>& gameHistory = {}, InfoCallback info = nullptr);

    static std::string scoreToUci(int score);   // "cp 34" or "mate 3"
    static constexpr int MATE = 30000;

private:
    struct TTEntry { uint64_t key = 0; uint32_t move = 0; int16_t score = 0; int8_t depth = 0; uint8_t flag = 0; };
    int negamax(const Position& p, uint64_t h, int depth, int alpha, int beta, int ply, bool allowNull);
    int quiesce(const Position& p, uint64_t h, int alpha, int beta, int ply);
    bool isRepetition(const Position& p, uint64_t h) const;
    void checkTime();
    void orderMoves(const Position& p, std::vector<Move>& moves, std::vector<int>& scores, uint32_t ttMove, int ply) const;

    std::vector<TTEntry> tt_;
    size_t ttMask_ = 0;
    std::atomic<bool> stopFlag_{false};
    bool stopped_ = false;
    bool allowStop_ = false;
    uint64_t nodes_ = 0, maxNodes_ = 0;
    int64_t hardMs_ = 0;
    int64_t startMs_ = 0;
    std::vector<uint64_t> keys_;                // game history + current search path
    Move pv_[MAX_PLY + 1][MAX_PLY + 1];
    int pvLen_[MAX_PLY + 1];
    Move killers_[MAX_PLY + 1][2];
    int history_[2][64][64];
    int lmr_[64][64];
};

} // namespace ca
