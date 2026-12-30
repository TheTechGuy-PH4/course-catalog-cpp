import subprocess,sys,unittest
from pathlib import Path
BINARY=Path(sys.argv.pop(1)).resolve()
ROOT=Path(__file__).resolve().parents[1]
def run(*args,input=None):
    return subprocess.run([str(BINARY),*args],cwd=ROOT,input=input,text=True,capture_output=True,timeout=5)
class CliTests(unittest.TestCase):
    def test_list_has_eight_sorted_courses(self):
        result=run('--list'); self.assertEqual(result.returncode,0,result.stderr)
        codes=[line.split(' | ')[0] for line in result.stdout.splitlines() if ' | ' in line]
        self.assertEqual(codes,sorted(codes)); self.assertEqual(len(codes),8)
    def test_lookup_does_not_print_false_missing_error(self):
        result=run('--course','csci100'); self.assertEqual(result.returncode,0); self.assertIn('Introduction to Computer Science',result.stdout); self.assertNotIn('not found',result.stdout)
    def test_transitive_counts_are_unique(self):
        result=run('--prerequisites','CSCI400'); self.assertEqual(result.returncode,0); self.assertIn('chains: 7',result.stdout)
    def test_missing_file_and_unknown_course(self):
        for args in [('--file','missing.csv','--list'),('--course','ZZ99')]:
            with self.subTest(args=args): self.assertEqual(run(*args).returncode,2)
    def test_unknown_or_incomplete_arguments(self):
        for args in [('--wrong',),('--course',),('--list','--list')]:
            with self.subTest(args=args): self.assertEqual(run(*args).returncode,2)
    def test_eof_and_invalid_menu_recover(self):
        self.assertEqual(run(input='').returncode,0)
        result=run(input='nonsense\n1\n\n1\n\n2\nCSCI100\n4\nCSCI400\n4\nCSCI400\n0\n')
        self.assertEqual(result.returncode,0); self.assertEqual(result.stdout.count('Loaded 8 courses.'),2); self.assertEqual(result.stdout.count('chains: 7'),2)
if __name__=='__main__': unittest.main()
