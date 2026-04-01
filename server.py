import http.server
import socketserver
import subprocess
import json
import os

PORT = 8000

class CompilerHandler(http.server.SimpleHTTPRequestHandler):
    def do_POST(self):
        if self.path == '/compile':
            content_length = int(self.headers.get('Content-Length', 0))
            post_data = self.rfile.read(content_length)
            data = json.loads(post_data.decode('utf-8'))
            expression = data.get('expression', '')
            stdin_input = data.get('stdin', '')
            
            # We send "2\n{expression}\n" to stdin for our custom compiler
            custom_compiler_input = f"2\n{expression}\n"
            
            try:
                # Use the fast, delay-free version from the original folder
                exe_path = '..\\compiler_phases\\compiler_demo.exe'
                if not os.path.exists(exe_path):
                    exe_path = '../compiler_phases/compiler_demo.exe'

                process = subprocess.Popen(
                    [exe_path], 
                    stdin=subprocess.PIPE, 
                    stdout=subprocess.PIPE, 
                    stderr=subprocess.PIPE,
                    text=True
                )
                stdout, stderr = process.communicate(input=custom_compiler_input, timeout=10)
                
                # Cleanup the interactive menu text from the output
                if "========================================" in stdout:
                    parts = stdout.split("========================================", 1)
                    if len(parts) > 1:
                        stdout = "========================================" + parts[1]
                
                # Sandbox execution using g++
                execution_output = ""
                try:
                    with open("temp.cpp", "w") as f:
                        # Ensure basic headers if they were missed
                        if "#include" not in expression:
                            f.write("#include <iostream>\nusing namespace std;\n")
                        f.write(expression)
                    
                    compile_proc = subprocess.Popen(["g++", "temp.cpp", "-o", "temp.exe"], stdout=subprocess.PIPE, stderr=subprocess.PIPE, text=True)
                    compile_out, compile_err = compile_proc.communicate(timeout=10)
                    
                    if compile_proc.returncode == 0:
                        # Pipe the user-provided stdin to the execution process
                        run_proc = subprocess.Popen(["temp.exe"], stdin=subprocess.PIPE, stdout=subprocess.PIPE, stderr=subprocess.PIPE, text=True)
                        run_out, run_err = run_proc.communicate(input=stdin_input, timeout=10)
                        execution_output = run_out.strip()
                        if run_err:
                            execution_output += "\nError: " + run_err.strip()
                    else:
                        execution_output = "Build Failed: " + compile_err.strip()
                except subprocess.TimeoutExpired:
                    execution_output = "Execution Timeout: The program took too long or is waiting for input."
                except Exception as ex:
                    execution_output = f"Execution Error: {str(ex)}"

                self.send_response(200)
                self.send_header('Content-Type', 'application/json')
                self.end_headers()
                self.wfile.write(json.dumps({'output': stdout, 'error': stderr, 'execution': execution_output}).encode('utf-8'))
            except Exception as e:
                self.send_response(500)
                self.send_header('Content-Type', 'application/json')
                self.end_headers()
                self.wfile.write(json.dumps({'error': str(e)}).encode('utf-8'))
        else:
            self.send_response(404)
            self.end_headers()

print(f"Starting Local Web Compiler on http://localhost:{PORT}")
print("Press Ctrl+C to stop the server.")
with socketserver.TCPServer(("", PORT), CompilerHandler) as httpd:
    httpd.serve_forever()
