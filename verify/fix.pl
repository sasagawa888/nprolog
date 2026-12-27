% ==========================================================
% Regression test of bug fixes
% ?- ['./verify/fix.pl'].
% ?- alltest.
% "wrong ..." is displayed when a test fails.
% ==========================================================

verify(X) :- call(X), !.
verify(X) :- write('wrong '), write(X), nl.

% goal must raise error E
verify_error(G,E) :-
    catch((G, R = no_error),error(X,_),R = X),
    (R = E -> true ; write('wrong '), write(G), write(' -> '), write(R), nl).

alltest :- test(T), write(T), nl, fail.
alltest :- write(done), nl.

:- dynamic(fx/1).
:- dynamic(cnt/1).

mem(X,[X|_]).
mem(X,[_|L]) :- mem(X,L).

cut1(X) :- mem(X,[1,2,3]), (X > 1, ! ; fail).
cut1(9).
cut2(X) :- (true -> ! ; true), X = 1.
cut2(2).
cut3(X) :- call((X = 1, ! ; X = 2)).
cut3(3).
cut4(X) :- X = 1, call(!).
cut4(2).
cut5 :- \+ (!, fail).

curop(X) :- current_op(700,xfx,X).
loop(0) :- !.
loop(N) :- catch(true,_,true), M is N - 1, loop(M).

test(integer) :-
    verify(2 =:= -7 mod 3), verify(-2 =:= 7 mod -3),
    verify(1099511627776 =:= 1 << 40),
    verify(4294967295 =:= 0xFFFFFFFF),
    verify(18000000000000000000 =:= 9000000000000000000 + 9000000000000000000),
    verify(9000000000000000000 =:= 8999999999999999999 + 1),
    verify(5 =:= -100000000000000000000 mod 7),
    verify(999999999 =:= 100000000000000000000000000000 // 100000000000000000001),
    verify(-100000000000000000000 < 1), verify(10000000000 =:= 1.0e10),
    verify(6 =:= 5 xor 3), verify(-6 =:= \ 5).

test(float) :-
    verify(2.57 =:= round(2.567,2)), verify(100000.0 =:= 10000000000 ^ 0.5),
    verify(100000000000000000000 =:= integer(1.0e20)).

test(eval_error) :-
    verify_error(X is 7.0 // 2,type_error(integer,_)),
    verify_error(X is 1 - [],type_error(number,_)),
    verify_error(X is (1,2),_),
    verify_error(X is a + 1,type_error(number,a)).

test(term) :-
    verify(\+ ground(f(a,b,_))), verify(\+ (foo(a) == [foo,a])),
    verify((copy_term(f(X,Y,X),f(1,2,Z)), Z == 1)),
    verify((functor([a,b],F,N), F/N == '.'/2)),
    verify(([a,b] =.. L1, L1 == ['.',a,[b]])),
    verify((functor([a,b],'.',2))), verify(([a,b] =.. ['.',a,[b]])),
    verify((length(L2,2), L2 = [_,_])), verify((length([a|T],3), T = [_,_])).

test(order) :-
    verify((sort([f(b),f(a),f(b)],L1), L1 == [f(a),f(b)])),
    verify((sort([c,1,a,2.5,f(x),[]],L2), L2 == [1,2.5,[],a,c,f(x)])),
    verify((keysort([b-1,a-2,b-0,a-1],L3), L3 == [a-2,a-1,b-1,b-0])),
    verify(compare(<,f(1,2),f(1,3))), verify([1,2] @> [1,1]).

test(parser) :-
    verify(a-b-c == (a-b)-c), verify(2^3^4 == 2^(3^4)),
    verify((X = a/2^3, X = a/Y, Y == 2^3)), verify(-1 =:= 1 - 2),
    verify(4 =:= 1 - -3), verify(-(1) =:= -1), verify(97 =:= 0'a),
    verify(12354 =:= 0'あ), verify((Z = (a:-b,c), Z = (H:-_), H == a)).

test(string_term) :-
    verify((string_term($f(X,Y,X)$,T), T = f(1,2,Z), Z == 1)),
    verify((string_term(S1,1-(2-3)), S1 == $1-(2-3)$)),
    verify((string_term(S2,(a+b)*c), S2 == $(a+b)*c$)),
    verify((string_term(S3,1 - (-1)), S3 == $1- -1$)),
    verify_error(string_term($foo($,_),syntax_error(_)),
    verify(true).

test(cut) :-
    verify((findall(X1,cut1(X1),L1), L1 == [2])),
    verify((findall(X2,cut2(X2),L2), L2 == [1])),
    verify((findall(X3,cut3(X3),L3), L3 == [1,3])),
    verify((findall(X4,cut4(X4),L4), L4 == [1,2])),
    verify(cut5),
    verify(((mem(X5,[1,2,3]),true),(X5 > 1,true))).

test(subsumes_term) :-
    verify(\+ subsumes_term('X',_)), verify(subsumes_term(f(_,_),f(_,1))).

test(negation) :-
    verify((\+ (X = 1, fail), var(X))), verify((f(Y,a) \= f(1,b), var(Y))),
    verify((( Z = 1, fail -> true ; var(Z)))).

test(catch) :-
    verify((findall(X1,catch(mem(X1,[1,2,3]),_,true),L1), L1 == [1,2,3])),
    verify((catch((catch(true,a,fail),throw(a)),a,true))),
    verify((catch(throw(f(A,_,A)),f(X2,_,Z2),X2 = 1), Z2 == 1, var(A))),
    verify((catch((mem(X3,[1,2,3]),X3 > 1,throw(e(X3))),e(Y3),true), Y3 == 2)),
    verify(loop(20000)).

test(findall) :-
    verify((findall(X1-L,(mem(X1,[1,2]),findall(Y1,mem(Y1,[a,b]),L)),L1),
            L1 == [1-[a,b],2-[a,b]])),
    verify((findall(Y2-L2,bagof(X2,mem(X2-Y2,[1-a,2-b,3-a]),L2),L3),
            L3 == [a-[1,3],b-[2]])),
    verify((bagof(X4,Y4^mem(X4-Y4,[1-a,2-b]),L4), L4 == [1,2])),
    verify((setof(X5,mem(X5,[c,a,b,a]),L5), L5 == [a,b,c])).

test(database) :-
    retractall(fx(_)), assertz(fx(1)), assertz(fx(2)), assertz(fx(3)),
    verify((retract(fx(2)), findall(X1,fx(X1),L1), L1 == [1,3])),
    verify((findall(X2,retract(fx(X2)),L2), L2 == [1,3])),
    verify(\+ fx(_)),
    assertz((fx(X3) :- X3 = 1 - [])),
    verify((fx(X4), X4 == 1 - [])), retractall(fx(_)),
    assertz(fx({a})), verify(fx({a})), retractall(fx(_)),
    assertz(fx(f(X5,X5))), verify((fx(f(1,Z5)), Z5 == 1)), retractall(fx(_)).

test(text) :-
    verify((atom_length('a\\b',N1), N1 == 3)), verify((atom_length([],N2), N2 == 2)),
    verify((name(X3,[52,50]), integer(X3))), verify((name(42,L4), L4 == [52,50])),
    verify((char_code('\n',X5), X5 == 10)),
    verify((substring($日本語です$,2,2,S6), S6 == $本語$)),
    verify((int_text(X7,$12345678901$), X7 == 12345678901)),
    verify((atom_codes([],L8), L8 == [91,93])).

test(gc) :-
    verify((mem(X,[f(1)]), Y = [X,X], gc(full), Y == [f(1),f(1)])),
    verify((gc(full), system(append/N), integer(N))),
    verify((gc(full), current_op(P,_,is), P == 700)).

test(between) :-
    verify((findall(X,between(2147483646,2147483648,X),L),
            L == [2147483646,2147483647,2147483648])),
    verify(\+ succ(_,0)).

test(operator) :-
    verify((findall(X,curop(X),L), mem(is,L))),
    op(200,xfy,&&), op(300,fy,&&), op(310,fy,&&),
    verify((findall(P-S,current_op(P,S,&&),L2), L2 == [310-fy,200-xfy])),
    reset_op, verify(\+ current_op(_,_,&&)).

test(resource) :-
    verify_error((X = f(X), copy_term(X,_)),_).
