#include "NetworkModule.h"

bool NetworkModule::addLocation(const string& name)
{
    return graph.addLocation(name);
}

bool NetworkModule::addRoad(const string& source,const string& destination,double distance)
{
    return graph.addRoad(source, destination, distance);
}

void NetworkModule::displayNetwork() const
{
    graph.displayNetwork();
}

void NetworkModule::bfs(const string& start) const
{
    graph.bfs(start);
}

void NetworkModule::dfs(const string& start) const
{
    graph.dfs(start);
}

bool NetworkModule::isReachable(
    const string& source,
    const string& destination) const
{
    return graph.isReachable(source, destination);
}

void NetworkModule::shortestPath(
    const string& source,
    const string& destination) const
{
    graph.shortestPath(source, destination);
}

void NetworkModule::minimumSpanningTree() const
{
    graph.minimumSpanningTree();
}