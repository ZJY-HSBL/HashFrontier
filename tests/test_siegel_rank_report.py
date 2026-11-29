import csv,importlib.util, pathlib,tempfile,unittest
from math import comb
spec=importlib.util.spec_from_file_location('report',pathlib.Path(__file__).resolve().parents[1]/'scripts/report_siegel_rank_v027.py');m=importlib.util.module_from_spec(spec);spec.loader.exec_module(m)
class Audit(unittest.TestCase):
    def setUp(self):
        self.rows=[]
        for n,r,d,s in sorted(m.EXPECTED):
            self.rows.append(dict(zip(m.FIELDS,[n,r,d,4,s,1,sum(comb(n,i) for i in range(1,5)),0,'',1,2,3,n*d*4,r*8,42])))
    def runaudit(self):
        with tempfile.TemporaryDirectory() as t:
            f=pathlib.Path(t)/'raw.csv'
            with f.open('w',newline='') as h:
                w=csv.DictWriter(h,fieldnames=m.FIELDS);w.writeheader();w.writerows(self.rows)
            return m.audit(f)
    def test_valid(self):self.assertEqual(len(self.runaudit()[0]),540)
    def test_missing(self):
        self.rows.pop()
        with self.assertRaises(ValueError):self.runaudit()
    def test_duplicate(self):
        self.rows[-1]=self.rows[0].copy()
        with self.assertRaises(ValueError):self.runaudit()
    def test_incomplete_positive(self):
        self.rows[0]['subsets_checked']=1
        with self.assertRaises(ValueError):self.runaudit()
    def test_bad_witness(self):
        self.rows[0].update(certified=0,witness_size=2,witness='1|1')
        with self.assertRaises(ValueError):self.runaudit()
    def test_negative(self):
        self.rows[0].update(certified=0,witness_size=2,witness='0|1',subsets_checked=17)
        self.assertEqual(len(self.runaudit()[0]),540)
