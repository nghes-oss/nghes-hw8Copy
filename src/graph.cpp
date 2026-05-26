#include "graph.h"

void error(string msg)
{
	cerr << "Error: " << msg << endl;
}

DisjointSet::DisjointSet(int numVertices) 
{
	for (int i = 0; i < numVertices; i++){
		makeSet(i);
	}
}

void DisjointSet::makeSet(Vertex x)
{
	subsets.push_back(Set(x));
}

Vertex DisjointSet::findSet(Vertex x)
{
	if (subsets[x].parent == x)
		return x;

	subsets[x].parent = findSet(subsets[x].parent);
	return subsets[x].parent;
}

void DisjointSet::unionSets(Vertex x, Vertex y)
{
	x = findSet(x);
	y = findSet(y);
	if (x == y)
		return;
	
	subsets[x].parent = y;
}

Graph Graph::sort_edges() const
{
	Graph sorted = *this;

	sort(sorted.begin(), sorted.end(),
		[](const Edge& a, const Edge& b) {
			return a.weight < b.weight;
		});

	return sorted;

}

VertexList Graph::edges_from(Vertex vertex) const
{
	VertexList adjacent;
	for (const Edge e : *this) {
		if (e.u == vertex)
			adjacent.push_back(e.v);
	}

	return adjacent;
		
}

EdgeList Kruskals(const Graph& G)
{
	DisjointSet ds{G.numVertices}; // Does makeSet() for each vertex
	const Graph& sorted_edges = G.sort_edges();
	size_t solution_size = G.numVertices-1;
	EdgeList result;

	for (Edge e : sorted_edges)
	{
		Vertex uRoot = ds.findSet(e.u);
		Vertex vRoot = ds.findSet(e.v);

		if (uRoot != vRoot) // Disconnected trees
		{
			ds.unionSets(uRoot, vRoot);
			result.push_back(e);
			if(result.size() >= solution_size) break;
		}
	}

	return result;
}

int sum_weights(EdgeList const& L)
{
	int sum = 0;
	for (Edge e : L)
	{
		sum += e.weight;
	}

	return sum;
}

void file_to_graph(string filename, Graph & G)
{
	ifstream file;
	file.open(filename);
	file >> G;
	file.close();

}

VertexList dfs(const Graph& graph, Vertex startVertex)
{
	VertexList result;
	vector<bool> visited(graph.size(), false);
	stack<Vertex> stk;
	visited[startVertex] = true;

	stk.push(startVertex);
	while(!stk.empty()){
		Vertex vertex = stk.top();
		stk.pop();
		result.push_back(vertex);
			for (Vertex v: graph.edges_from(vertex)){
				if (!visited[v]){
					visited[v]=true;
					stk.push(v);
				}
			}
		}

	return result; 
}

VertexList bfs(const Graph& graph, Vertex startVertex)
{	
	VertexList result;
	vector<bool> visited(graph.size(), false);
	queue<Vertex> que;
	visited[startVertex] = true;
	que.push(startVertex);

	while(!que.empty()){
		Vertex vertex = que.front();
		que.pop();
		result.push_back(vertex);
			for (Vertex v: graph.edges_from(vertex)){
				if (!visited[v]){
					visited[v]=true;
					que.push(v);
				}
			}
		}

	return result; 
}

string get_arg(int argc, char *argv[], string def)
{
	if (argc > 1)
		return string(argv[1]);
	else
		return def;
}


