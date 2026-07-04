/*#include "cube.h"
#include<unordered_map>
#include<queue>
#include<algorithm>

string state_to_string(const State& s)
{
    return string(s.begin(), s.end());
}

vector<string> bfs(const State& start)
{
    if(is_solved(start)) return {};

    unordered_map<string, pair<int, string>> visited;
    queue<State> q;
    q.push(start);
    
    string start_str = state_to_string(start);
    visited[start_str] = {-1, ""};

    while(!q.empty())
    {
        State curr = q.front();
        q.pop();
        string curr_str = state_to_string(curr);

        for(int i = 0; i<18; ++i)
        {
            State next = apply_move(curr, ALL_MOVES[i].move);
            string next_str = state_to_string(next);

            if(visited.count(next_str)) continue;

            visited[next_str] = {i, curr_str};
            if(is_solved(next))
            {
                vector<string> path;
                string trace = next_str;
                while(visited[trace].first != -1)
                {
                    path.push_back(ALL_MOVES[visited[trace].first].name);
                    trace = visited[trace].second;
                }
                reverse(path.begin(), path.end());
                return path;
            }

            q.push(next);
        }
    }

    return {};
}

vector<string> bi_bfs(const State& start)
{
    if(is_solved(start)) return {};

    unordered_map<string, pair<int, string>> fwd_vis, bwd_vis;
    
    queue<State> fq, bq;
    fq.push(start);
    bq.push(solved);

    string start_str = state_to_string(start);
    string solved_str = state_to_string(solved);
    fwd_vis[start_str] = {-1, ""};
    bwd_vis[solved_str] = {-1, ""};

    auto expand = [&](queue<State>& q, bool isFwd,
        unordered_map<string, pair<int, string>>& thisVis,
        unordered_map<string, pair<int, string>>& otherVis) -> string
    {
        int level = q.size();
        while(level--)
        {
            State curr = q.front();
            string curr_str = state_to_string(curr);
            q.pop();

            for(int i = 0; i<18; ++i)
            {
                State next = (isFwd) ? apply_move(curr, ALL_MOVES[i].move) 
                : apply_move(curr, inv(ALL_MOVES[i].move));
                string next_str = state_to_string(next);
                
                if(thisVis.count(next_str)) continue;
                thisVis[next_str] = {i, curr_str};

                if(otherVis.count(next_str))
                    return next_str;
                
                q.push(next);
            }
        }
        return "";
    };

    auto reconstruct = [&](const string& meeting) -> vector<string>
    {
        vector<string> path;
        string trace = meeting;
        while(fwd_vis[trace].first != -1)
        {
            path.push_back(ALL_MOVES[fwd_vis[trace].first].name);
            trace = fwd_vis[trace].second;
        }
        reverse(path.begin(),path.end());

        trace = meeting;
        while(bwd_vis[trace].first != -1)
        {
            path.push_back(ALL_MOVES[bwd_vis[trace].first].name);
            trace = bwd_vis[trace].second;
        }
        return path;
    };
    
    while(!fq.empty() && !bq.empty())
    {
        string meeting = expand(fq,true,fwd_vis,bwd_vis);
        if(!meeting.empty()) return reconstruct(meeting);

        meeting = expand(bq, false, bwd_vis, fwd_vis);
        if(!meeting.empty()) return reconstruct(meeting);
    }

    return {};
}*/