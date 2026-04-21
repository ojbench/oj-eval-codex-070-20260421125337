#include <bits/stdc++.h>
#include "task.hpp"
#include "cpu.hpp"
#include "src.hpp"

using namespace std;
using namespace sjtu;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int m; if (!(cin >> m)) return 0;
    struct Op { int op; unsigned trig; Task t; };
    vector<Op> ops; ops.reserve(m);
    for (int i=0;i<m;++i){
        int op; unsigned trig; cin>>op>>trig;
        if(op==0){ unsigned id,p,t; cin>>id>>p>>t; ops.push_back({op,trig,Task(id,p,t)}); }
        else { unsigned id,p; cin>>id>>p; Task tmp(id,p,0); ops.push_back({op,trig,tmp}); }
    }
    int CPUType; cin>>CPUType;
    CPU *processor = nullptr;
    if(CPUType==0) processor = new CPU_FCFS();
    else if(CPUType==1) processor = new CPU_SRTF();
    else processor = new CPU_PRIORITY();

    vector<pair<CPUState,uint>> ans; ans.reserve(1001);
    int time=0,cur=0;
    while(time<=1000){
        while(cur<ops.size() && ops[cur].trig==time){
            if(ops[cur].op==0) processor->addTask(ops[cur].t);
            else processor->changePriority(ops[cur].t.task_id, ops[cur].t.priority);
            ++cur;
        }
        ans.push_back(processor->run());
        ++time;
    }
    for(auto &p: ans){ cout<< (int)p.first << ' ' << p.second << "\n"; }
    delete processor;
    return 0;
}
