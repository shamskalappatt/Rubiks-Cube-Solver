#include "cube.h"

Move identity()
{
    Move m;
    for(int i = 0; i<54; ++i)
        m[i] = i;
    return m;
}

const State solved = {
    0,0,0,0,0,0,0,0,0,
    1,1,1,1,1,1,1,1,1,
    2,2,2,2,2,2,2,2,2,
    3,3,3,3,3,3,3,3,3,
    4,4,4,4,4,4,4,4,4,
    5,5,5,5,5,5,5,5,5
};

State apply_move(const State& s, const Move& m)
{
    State r;
    for(int i = 0; i<54; ++i)
        r[i] = s[m[i]];
    return r;
}

Move compose(const Move& a, const Move& b)
{
    Move r;
    for(int i = 0; i<54; ++i)
        r[i] = a[b[i]];
    return r;
}

Move inv(const Move& m)
{
    Move r;
    for(int i = 0; i<54; ++i)
        r[m[i]] = i;
    return r;
}

Move make_move(initializer_list<vector<int>> cycles)
{
    Move m = identity();
    for(auto& cyc : cycles)
    {
        int n = cyc.size();
        for(int i = 0; i<n; ++i)
            m[cyc[i]] = cyc[(i-1+n)%n];
    }
    return m;
}

static const Move U = make_move
({
    {0,2,8,6}, {1,5,7,3},
    {36,53,9,18}, {37,52,10,19}, {38,51,11,20}
});

static const Move D = make_move({
    {27,29,35,33},{28,32,34,30},
    {24,15,47,42},{25,16,46,43},{26,17,45,44}
});

static const Move F = make_move
({
    {18,20,26,24}, {19,23,25,21},
    {6,9,29,44},{7,12,28,41},{8,15,27,38}
});

static const Move B = make_move
({
    {45,47,53,51}, {46,50,52,48},
    {33,17,2,36}, {34,14,1,39}, {35,11,0,42}
});

static const Move R = make_move
({
    {9,11,17,15}, {10,14,16,12},
    {5,50,32,23}, {8,53,35,26}, {2,47,29,20}
});
static const Move L = make_move
({
    {36,38,44,42}, {37,41,43,39},
    {0,18,27,45}, {3,21,30,48}, {6,24,33,51}
});


const vector<MoveTable> ALL_MOVES = {
    {U, "U"},
    {inv(U), "U'"},
    {compose(U,U), "U2"},
    {D, "D"},
    {inv(D), "D'"},
    {compose(D,D), "D2"},
    {F, "F"},
    {inv(F), "F'"},
    {compose(F,F), "F2"},
    {B, "B"},
    {inv(B), "B'"},
    {compose(B,B), "B2"},
    {R, "R"},
    {inv(R), "R'"},
    {compose(R,R), "R2"},
    {L, "L"},
    {inv(L), "L'"},
    {compose(L,L), "L2"}
};

bool is_solved(const State& s)
{
    return s == solved;
}

void print_state(const State& s) {
    auto cell = [&](int i){ return FACE_CHARS[s[i]]; };
    // U
    cout << "    " << cell(0) << cell(1) << cell(2) << "\n";
    cout << "    " << cell(3) << cell(4) << cell(5) << "\n";
    cout << "    " << cell(6) << cell(7) << cell(8) << "\n";
    // L F R B
    for (int row=0; row<3; row++) {
        cout
            << cell(36+row*3) << cell(37+row*3) << cell(38+row*3) << " "
            << cell(18+row*3) << cell(19+row*3) << cell(20+row*3) << " "
            << cell( 9+row*3) << cell(10+row*3) << cell(11+row*3) << " "
            << cell(45+row*3) << cell(46+row*3) << cell(47+row*3) << "\n";
    }
    // D
    cout << "    " << cell(27) << cell(28) << cell(29) << "\n";
    cout << "    " << cell(30) << cell(31) << cell(32) << "\n";
    cout << "    " << cell(33) << cell(34) << cell(35) << "\n";
}

// Scramble: apply N random moves, return the move sequence
vector<int> scramble(State& s, int n) {
    mt19937 rng(42);
    uniform_int_distribution<int> dist(0, 17);
    vector<int> seq;
    for (int i = 0; i < n; i++) {
        int m = dist(rng);
        s = apply_move(s, ALL_MOVES[m].move);
        seq.push_back(m);
    }
    return seq;
}

/* ── Validation ───────────────────────────────────────────────────────────────

void run_tests() {
    // Test 1: applying a move then its inverse returns to solved
    for (int i = 0; i < 18; i += 3) {  // every CW move
        State s = solved;
        s = apply_move(s, ALL_MOVES[i].move);
        s = apply_move(s, ALL_MOVES[i+1].move);  // inverse
        assert(is_solved(s) && "move + inverse should be identity");
    }

    // Test 2: applying any move 4 times returns to solved
    for (int i = 0; i < 18; i++) {
        State s = solved;
        for (int k = 0; k < 4; k++) s = apply_move(s, ALL_MOVES[i].move);
        if (!is_solved(s)) {
            cout << "FAILED move^4 for: " << ALL_MOVES[i].name << "\n";
        }
        assert(is_solved(s) && "move^4 should be identity");
    }

    // Test 3: sexy move (R U R' U') x6 = identity
    State s = solved;
    for (int k = 0; k < 6; k++) {
        s = apply_move(s, R);
        s = apply_move(s, U);
        s = apply_move(s, inv(R));
        s = apply_move(s, inv(U));
    }

    print_state(s);
    assert(is_solved(s) && "sexy move x6 should be identity");

    s = solved;
    for(int k = 0; k < 6; k++) {
        s = apply_move(s, R);
        s = apply_move(s, U);
        s = apply_move(s, inv(R));
        s = apply_move(s, U);
        s = apply_move(s, R);
        s = apply_move(s, compose(U,U)); // U2
        s = apply_move(s, inv(R));
    }
    assert(is_solved(s) && "Sune x6 should be identity");

    // Test 5: F move x4 = identity (already covered but let's do F R U R' U' F' which takes 6 reps)
    s = solved;
    for(int k = 0; k < 6; k++) {
        s = apply_move(s, F);
        s = apply_move(s, R);
        s = apply_move(s, U);
        s = apply_move(s, inv(R));
        s = apply_move(s, inv(U));
        s = apply_move(s, inv(F));
    }
    assert(is_solved(s) && "F R U R' U' F' x6 should be identity");
}*/