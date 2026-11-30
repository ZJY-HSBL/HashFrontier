"""Conservative finite feasibility screen of Siegel manuscript Theorem 4.
k=1 only: avoids manuscript ambiguity between c and kc in the general case.
No graph is constructed by this script. Integer sizes are exact; log inequality
evaluated in double with an explicit margin, not a formal numerical proof.
"""
import csv, math, sys
from pathlib import Path
def ceil_root(x,c):
    lo,hi=0,1
    while hi**c<x: hi*=2
    while hi-lo>1:
        mid=(lo+hi)//2
        if mid**c>=x: hi=mid
        else: lo=mid
    return hi
def matrix():
    for b in (12,24,48,96,192,384,768,1536):
        for den in (3,4,6):
            eps=1/den;c=den;I=1<<(b//den);O=ceil_root(I,c)
            for d in (4,8,16,32,64,128,256):
                for kap in (4,16,64):
                    for failure in (1,2):
                        margin=eps/2-2/d-failure/(d*eps)-(1+math.log(d)+math.log(kap))/(eps*b*math.log(2))
                        second_margin=b*math.log(2)*eps*eps/2-math.log(1/eps)
                        admissible=margin>=1e-12 and second_margin>1e-12 and d<=O and kap<=I
                        words=O**c;reads=d**c;graph_bytes=(I*d*(O-1).bit_length()+7)//8
                        table_bytes=8*words
                        # This is a model of bit-packed adjacency plus 64-bit table payload, not RSS.
                        yield dict(log2_n=b,epsilon_denominator=den,degree=d,kappa=kap,failure_exponent=failure,
                            c=c,base_left=I,base_right=O,margin=margin,second_margin=second_margin,
                            sufficient_conditions=int(admissible),product_reads=reads,table_words=words,
                            graph_payload_bytes=graph_bytes,table_payload_bytes=table_bytes,
                            graph_seed_order=kap*d**(c-1),table_seed_order=kap*reads,
                            within_256gib_payload=int(graph_bytes+table_bytes<=256*2**30),
                            within_1m_reads=int(reads<=1000000))
def main(out):
    rows=list(matrix())
    assert len(rows)==1008
    assert all(a['base_right']**a['c']>=a['base_left'] and (a['base_right']-1)**a['c']<a['base_left'] for a in rows)
    with out.open('w',newline='') as f:
        w=csv.DictWriter(f,fieldnames=list(rows[0]));w.writeheader();w.writerows(rows)
if __name__=='__main__': main(Path(sys.argv[1]))
