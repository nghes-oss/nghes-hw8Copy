#include <gtest/gtest.h>
#include <sstream>

#include "graph.h"

TEST(File, CreateGraph)
{
	string filename = "src/small.txt"; 
	Graph G;
	file_to_graph(filename, G);

	EXPECT_EQ(4, G.numVertices);
	cout << G << endl;

}

/*
TEST(File, Arg)
{
	const char *argv[] = {"", "src/medium.txt"};
	string filename = get_arg(2, argv, "src/small.txt");
	Graph G;
	file_to_graph(filename, G);

	EXPECT_EQ(6, G.numVertices);
	cout << G << endl;
}
*/

TEST(DisjointSet, Makeset_Find)
{
	string filename = "src/small.txt";
	Graph G;
	file_to_graph(filename, G);

	DisjointSet ds{G.numVertices};

	EXPECT_EQ(0, ds.findSet(0));
	EXPECT_EQ(1, ds.findSet(1));
	EXPECT_EQ(2, ds.findSet(2));
	EXPECT_EQ(3, ds.findSet(3));


}

TEST(DisjointSet, Union)
{
	string filename = "src/small.txt";
	Graph G;
	file_to_graph(filename, G);

	DisjointSet ds{G.numVertices};

	ds.unionSets(0, 1);
	//0's parent is now 1's parent, which is 1

	EXPECT_EQ(1, ds.findSet(0));
	EXPECT_EQ(1, ds.findSet(1));

}

ostringstream buffer;

TEST(Graph, SortEdges)
{
	string filename = "src/small.txt";
	Graph G;
	file_to_graph(filename, G);

	Graph sorted = G.sort_edges();

	buffer << sorted;

	EXPECT_EQ(
		"(0,3,1) (3,1,2) (3,0,3) (1,2,3) (1,0,5) (2,3,8) ",
		buffer.str()
	);

	buffer.str("");
	

}

TEST(Graph, VertexList)
{
	string filename = "src/small.txt";
	Graph G;
	file_to_graph(filename, G);

	buffer << G.edges_from(0);
	EXPECT_EQ("3 ", buffer.str());
	buffer.str("");

	buffer << G.edges_from(1);
	EXPECT_EQ("0 2 ", buffer.str());
	buffer.str("");
	
	buffer << G.edges_from(2);
	EXPECT_EQ("3 ", buffer.str());
	buffer.str("");
	
	buffer << G.edges_from(3);
	EXPECT_EQ("0 1 ", buffer.str());
	buffer.str("");
	

}
