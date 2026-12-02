import subprocess
import sys

subprocess.run(["cmake", "-S", ".", "-B", "build/", "-DCMAKE_BUILD_TYPE=Release"], check=True)
subprocess.run(["cmake", "--build", "build", "--config", "Release", "-j4"], check=True)

if sys.platform == 'win32':
    subprocess.run(["build\\Release\\shapespace.exe"], check=True)
else:
    subprocess.run(["build/shapespace"], check=True)
