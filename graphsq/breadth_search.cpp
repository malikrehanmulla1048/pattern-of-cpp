#include<iostream>
#include<list>
#include<vector>
#include<queue>
using namespace std;
list<int>* l;
int V = 6;
void breadth_search(int source)
{
    vector<bool> isT(V,false);
    queue<int> q;
    q.push(source);
    isT[source] = true;
    while(!q.empty())
    {
        int f = q.front();
        q.pop();
        cout<< f <<endl;
        for(int v:l[f])
        {
            if(!isT[v])
            {
                q.push(v);
                isT[v] = true;
            }
        }
    }
}