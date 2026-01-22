import os
import base64
from pygments import highlight
from pygments.lexers import CppLexer
from pygments.formatters import HtmlFormatter

# CONFIGURATION
# ---------------------------------------------------------
SOURCE_FOLDER = "." 
OUTPUT_FILENAME = "FoCP_Project_Logic++_PDF.html"
IGNORED_FOLDERS = {".vs", ".vscode", "exe", "assets", "bin", "obj"}
# MAKE SURE YOUR IMAGE IS NAMED THIS AND IN THE SAME FOLDER
SCREENSHOT_FILENAME = "project_screenshot.png" 
# ---------------------------------------------------------

def get_file_lists(source_folder):
    h_files = []
    cpp_files = []
    
    for root, dirs, files in os.walk(source_folder):
        dirs[:] = [d for d in dirs if d not in IGNORED_FOLDERS]
        
        for filename in files:
            file_path = os.path.join(root, filename)
            if filename == os.path.basename(__file__): continue

            if filename.endswith(".h"):
                h_files.append(file_path)
            elif filename.endswith(".cpp"):
                cpp_files.append(file_path)
                
    h_files.sort()
    cpp_files.sort()
    
    return h_files, cpp_files

def generate_code_block(file_path, formatter):
    relative_path = os.path.relpath(file_path, SOURCE_FOLDER)
    
    try:
        with open(file_path, "r", encoding="utf-8") as f:
            code = f.read()
        
        formatted_code = highlight(code, CppLexer(), formatter)
        
        return f"""
        <div class="file-container">
            <div class="file-header">{relative_path}</div>
            {formatted_code}
        </div>
        """
    except Exception as e:
        print(f"Error reading {relative_path}: {e}")
        return ""

def get_image_base64(image_path):
    """Reads an image and converts it to a base64 string for embedding."""
    if not os.path.exists(image_path):
        print(f"Warning: Image file '{image_path}' not found.")
        return None
    with open(image_path, "rb") as img_file:
        return base64.b64encode(img_file.read()).decode('utf-8')

def generate_overview_section():
    """Generates the HTML for the project description and screenshot."""
    
    # 1. Get embedded image data using the variable defined at the top
    img_data = get_image_base64(SCREENSHOT_FILENAME)
    img_html = ""
    if img_data:
        img_html = f'<img src="data:image/png;base64,{img_data}" alt="Project Screenshot" class="project-image">'
    else:
        img_html = '<p style="color:red; font-weight:bold; text-align:center;">[Image not found. Please ensure project_screenshot.png is in the folder]</p>'

    # 2. Define the description text
    description_html = """
    <div class="section-header">Project Overview</div>
    
    <h2>Logic++ (Boolean expression minimizer and logic circuit diagram generator)</h2>

    <h3>Problem Statement:</h3>
    <p>Students frequently struggle to verify the process of Boolean algebra simplification, required in digital logic. There is a need for an app which can help students minimize and visualize Boolean functions.</p>

    <h3>Solution:</h3>
    <p>The proposed solution is Logic++, a C++ desktop application built using the Raylib/RayGui library. Logic++ addresses the problem by:</p>
    <ul>
        <li><b>Input:</b> Allowing the user to input any Boolean function up to 3 variables.</li>
        <li><b>Parser/Evaluator:</b> Parsing the Boolean function and generates the minterms.</li>
        <li><b>Algorithm Execution:</b> Implementing the Quine-McCluskey algorithm to generate the absolute minimal Sum-of-Products expression.</li>
        <li><b>Visualization:</b> Displaying the full Truth Table alongside the minimized expression and dynamically generate a clear circuit diagram of the minimized logic.</li>
    </ul>

    <h3>Impact:</h3>
    <ul>
        <li><b>Quantified Impact:</b> Providing statistics that show the reduction in the total number of logic gates between the unsimplified form and the final minimized form.</li>
        <li>Helps students verify their own K-map solutions.</li>
        <li>Demonstrates real-world application of Boolean logic in programming.</li>
        <li>Eliminates the time spent manually calculating minimization problems.</li>
        <li>Comparison of gate counts gives quantified demonstration of the economic effect of minimization.</li>
    </ul>
    <br>
    """
    
    # 3. Combine description and image
    return f"""
    <div class="final-section">
        {description_html}
        <h3>Screenshot:</h3>
        {img_html}
    </div>
    """

def create_colored_report():
    formatter = HtmlFormatter(style='colorful', full=True, linenos=True)
    css = formatter.get_style_defs('.highlight')
    
    custom_css = f"""
    <style>
        {css}
        body {{ font-family: 'Segoe UI', Tahoma, Geneva, Verdana, sans-serif; margin: 40px; background: #fff; color: #000; }}
        
        /* Cover Page Styles */
        .cover-page {{ text-align: center; margin-top: 150px; page-break-after: always; }}
        .cover-name {{ font-size: 100px; font-weight: bold; margin-bottom: 25px; }}
        .cover-details {{ font-size: 100px; margin-bottom: 12px; }}
        .cover-title {{ font-size: 100px; font-weight: bold; text-decoration: underline; margin-top: 80px; margin-bottom: 10px; }}
        .cover-subtitle {{ font-size: 80px; font-weight: bold; margin-bottom: 80px; }}
        .cover-footer {{ font-size: 80px; margin-top: 50px; font-weight: bold;}}
        
        /* Section Headers */
        .section-header {{
            font-size: 28px; font-weight: bold; margin-top: 50px; margin-bottom: 20px;
            border-bottom: 4px solid #333; padding-bottom: 10px; page-break-before: always;
        }}

        /* Code Block Styles */
        .file-header {{
            background-color: #f0f0f0; padding: 10px; border-left: 5px solid #007acc;
            margin-top: 30px; font-size: 16px; font-weight: bold; font-family: 'Consolas', monospace;
        }}
        .file-container {{ page-break-inside: avoid; }}
        pre {{ font-family: 'Consolas', 'Courier New', monospace; font-size: 14px; }}
        
        /* Overview Section Styles */
        .final-section {{ margin-top: 50px; page-break-after: always; }} /* Force break after overview */
        .final-section h2 {{ color: #007acc; }}
        .final-section h3 {{ margin-top: 25px; border-bottom: 2px solid #ccc; padding-bottom: 5px; }}
        .final-section ul {{ margin-top: 10px; }}
        .final-section li {{ margin-bottom: 8px; }}
        .project-image {{
            display: block; margin: 30px auto; max-width: 100%; height: auto;
            border: 1px solid #ddd; box-shadow: 0 4px 8px rgba(0,0,0,0.1);
        }}
    </style>
    """

    html_content = [f"<html><head>{custom_css}</head><body>"]

    # --- 1. Add Cover Page ---
    html_content.append("""
    <div class="cover-page">
        <div class="cover-name">Muhammad bin Shahzad</div>
        <div class="cover-details">542809</div>
        <div class="cover-details">BSCS-15A</div>
        <div class="cover-title">Logic++</div>
        <div class="cover-subtitle">FoCP Final Project</div>
        <div class="cover-footer">Code Documentation</div>
        <div class="cover-footer">25th December, 2025.</div>
    </div>
    """)

    # --- 2. Add Project Overview & Image (MOVED HERE) ---
    print("Adding project overview and image...")
    html_content.append(generate_overview_section())

    h_files, cpp_files = get_file_lists(SOURCE_FOLDER)

    # --- 3. Process .h Files ---
    if h_files:
        html_content.append('<div class="section-header">All .h Files:</div>')
        for file_path in h_files:
            html_content.append(generate_code_block(file_path, formatter))
            print(f"Added: {file_path}")

    # --- 4. Process .cpp Files ---
    if cpp_files:
        html_content.append('<div class="section-header">All .cpp Files:</div>')
        for file_path in cpp_files:
            html_content.append(generate_code_block(file_path, formatter))
            print(f"Added: {file_path}")

    html_content.append("</body></html>")

    with open(OUTPUT_FILENAME, "w", encoding="utf-8") as f:
        f.write("\n".join(html_content))

    print(f"\nSuccess! Generated {OUTPUT_FILENAME}")
    print("Open this file in your browser and print to PDF.")

if __name__ == "__main__":
    create_colored_report()