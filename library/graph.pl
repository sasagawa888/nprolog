% Graph library

%graph/2  list of vertex, list of edge
%graph([1, 2, 3, 4], [e(1, 2), e(1, 3), e(1, 4), e(2, 3), e(2, 4), e(3, 4)]).

:- module(graph,[graph/2,e/2,ed/2,ew/3,edw/3,generate_graph/3,vertex/2,edge/3,adjacent/3,connected/1,strongly_connected/1,
                 complete/1,generate_kn/2,reverse_graph/2,dijkstra/4,scc/2,topsort/2,dag/1]).

generate_graph(Vs,Es,G) :-
    G = graph(Vs,Es).

%vertex(graph(Vs,_), V).
vertex(G,V) :-
    arg(1,G,Vs),
    member(V,Vs).

%edge(graph(_,Es), U, V).
edge(G,U,V) :-
    arg(2,G,Es),
    type(G,undirected),
    member(e(U,V),Es).
edge(G,U,V) :-
    arg(2,G,Es),
    type(G,directed),
    member(ed(U,V),Es).
edge(G,U,V) :-
    arg(2,G,Es),
    type(G,undirected_weight),
    member(ew(U,V,_),Es).
edge(G,U,V) :-
    arg(2,G,Es),
    type(G,directed_weight),
    member(edw(U,V,_),Es).

type(G,undirected) :-
    arg(2,G,[e(_,_)|Es]).
type(G,undirected_weight) :-
    arg(2,G,[ew(_,_,_)|Es]).
type(G,directed) :-
    arg(2,G,[ed(_,_)|Es]).
type(G,directed_weight) :-
    arg(2,G,[edw(_,_,_)|Es]).


%adjacent(G, U, V).
adjacent(G,U,V) :-
    edge(G,U,V).
adjacent(G,U,V) :-
    edge(G,V,U).

%connected(G).
path(_,U,U,_).
path(G,U,V,P) :-
    adjacent(G,U,W),
    not(member(W,P)),
    path(G,W,V,[W|P]).

% path along direction of edge
dpath(_,U,U,_).
dpath(G,U,V,P) :-
    next_vertex(G,U,W),
    not(member(W,P)),
    dpath(G,W,V,[W|P]).

next_vertex(G,U,W) :-
    edge(G,U,W).
next_vertex(G,U,W) :-
    (type(G,undirected) ; type(G,undirected_weight)),
    edge(G,W,U).

connected(G) :-
    forall(
        (vertex(G,U), vertex(G,V)),
        path(G,U,V,[U])
    ).

strongly_connected(G) :-
    forall(
        (vertex(G,U), vertex(G,V)),
        dpath(G,U,V,[U])
    ).

%subgraph(G, Vs, SubG).


% control
forall(P, Q) :-
    \+ (P, \+ Q).

%complete(G).  if G is graph true, else fail. 
complete(G) :-
    forall(
        (vertex(G,U), vertex(G,V), U \= V),
        adjacent(G,U,V)
    ).

%generate_kn(N,G).  generate complete N dimension graph.
generate_kn(N,G) :-
    numlist(1,N,Vs),
    findall(e(U,V),
        ( member(U,Vs),
          member(V,Vs),
          U < V ),
        Es),
    generate_graph(Vs,Es,G).

numlist(N,N,[N]) :- !.
numlist(M,N,[M|Ns]) :-
    M1 is M+1,
    numlist(M1,N,Ns).

reverse_graph(G,graph(Vs,Rs)) :-
    arg(1,G,Vs),
    arg(2,G,Es),
    reverse_graph1(Es,Rs).

reverse_graph1([],[]).
reverse_graph1([ed(V,X)|Es],[ed(X,V)|Rs]) :-
    reverse_graph1(Es,Rs).


%------dijkstra shortest-path -----------------

% queue is list of [distance,[vertex,previous,...,Start]]
dijkstra(G,Start,Goal,Path) :-
    arg(2,G,Es),
    dijkstra1([[0,[Start]]],[],Es,Goal,Path),!.

dijkstra1([[_,[Goal|P]]|_],_,_,Goal,[Goal|P]) :- !.
dijkstra1([[_,[V|_]]|Q],Seen,Es,Goal,Path) :-
    member(V,Seen),!,
    dijkstra1(Q,Seen,Es,Goal,Path).
dijkstra1([[D,[V|P]]|Q],Seen,Es,Goal,Path) :-
    findall(X,dijkstra_next(Es,D,V,P,X),L),
    append(L,Q,Q1),
    sort(Q1,Q2),
    dijkstra1(Q2,[V|Seen],Es,Goal,Path).

dijkstra_next(Es,D,V,P,[D1,[W,V|P]]) :-
    dijkstra_edge(Es,V,W,C),
    D1 is D+C.

dijkstra_edge(Es,V,W,C) :- member(ew(V,W,C),Es).
dijkstra_edge(Es,V,W,C) :- member(ew(W,V,C),Es).
dijkstra_edge(Es,V,W,C) :- member(edw(V,W,C),Es).

% Strong-connected-component

:- dynamic(component/1).

%diterministic member/2
member1(X,[X|_]).

same_set(X,Y) :-
    sort(X,X1),
    sort(Y,Y1),
    X1 = Y1.


subset([],[]).
subset([X|L],[X|S]) :-
subset(L,S).
subset(L, [_|S]) :-
subset(L,S).

scc(G,C) :-
    abolish(component/1),
    assert(component([])),
    arg(1,G,Vs),
    arg(2,G,Es),
    member1(V,Vs),
    scc1(V,Vs,Es,[]),
    fail.
scc(_,C) :-
    compile(C).

scc1(S,Vs,Es,P) :-
    same_set(Vs,P).

scc1(V,Vs,Es,P) :-
    member(ed(V,X),Es),
    member(X,P),
    regist(V,X,P).


scc1(V,Vs,Es,P) :-
    member(ed(V,X),Es),
    not(member(X,P)),
    scc1(X,Vs,Es,[V|P]).


regist(V,X,P) :-
    regist1(X,P,C),
    sort([V|C],C1),
    assert(component(C1)).


regist1(X,[X|_],[X]).
regist1(X,[P|Ps],[P|Ys]) :-
    regist1(X,Ps,Ys).


compile(C) :-
    setof(X,(component(X),X \= []),Y),
    compile1(Y,C).

compile1([C],[C]).
compile1([C|Cs],X) :-
    compile2(C,Cs), % include superset
    compile1(Cs,X).
compile1([C|Cs],[C|X]) :-
    compile1(Cs,X).
        
compile2(X,[]) :- fail.
compile2(X,[Y|Ys]) :-
    subset(X,Y).
compile2(X,[Y|Ys]) :-
    not(subset(X,Y)),
    compile2(X,Ys).


%------------ topological sort------------



topsort(G,X) :-
    arg(1,G,Vs),
    arg(2,G,Es),
    topsort1(Vs,Es,X),!.

topsort1([],_,[]).
topsort1(Vs,Es,[V|X]) :-
    select(V,Vs,Rest),
    not((member(U,Rest),member(ed(U,V),Es))),!,
    topsort1(Rest,Es,X).

reverse([],[]).
reverse([X|Xs],Y) :-
    reverse(Xs,Y1),
    append(Y1,[X],Y).

%-------------DAG---------------------
% Directed acyclic graph
% When SCC has no result, G is DAG.
dag(G) :-
    not(scc(G,_)).