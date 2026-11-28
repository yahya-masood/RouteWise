#ifndef NETWORKMODULE_H
#define NETWORKMODULE_H

#include <string>
#include "Graph.h"

using namespace std;

class NetworkModule
{
private:
    Graph graph;

public:
    bool addLocation(const string& name);

    bool addRoad( const string& source, const string& destination,double distance  );

    void displayNetwork() const;
    
    void bfs(const string& start) const;

    void dfs(const string& start) const;

    bool isReachable(const string& source,const string& destination ) const;

    void shortestPath( const string& source, const string& destination ) const;

    void minimumSpanningTree() const;
};

#endif