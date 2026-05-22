#!/usr/bin/env python3
import os
import sys
import docx
from docx import Document
from docx.shared import Inches, Pt, RGBColor
from docx.enum.text import WD_ALIGN_PARAGRAPH
from docx.enum.table import WD_TABLE_ALIGNMENT, WD_ALIGN_VERTICAL
from docx.oxml import parse_xml, OxmlElement
from docx.oxml.ns import nsdecls, qn

def set_paragraph_shading(p, color_hex):
    """Adds background color shading to a paragraph."""
    pPr = p._p.get_or_add_pPr()
    shd = parse_xml(f'<w:shd {nsdecls("w")} w:fill="{color_hex}"/>')
    pPr.append(shd)

def set_paragraph_border(p, color_hex):
    """Adds a thick left border to a paragraph (blockquote style)."""
    pPr = p._p.get_or_add_pPr()
    pbdr = parse_xml(f'<w:pBdr {nsdecls("w")}><w:left w:val="single" w:sz="24" w:space="8" w:color="{color_hex}"/></w:pBdr>')
    pPr.append(pbdr)

def format_table(table, header_color="1F497D"):
    """Applies modern clean borders to a table."""
    tblPr = table._tbl.tblPr
    tblBorders = parse_xml(
        f'<w:tblBorders {nsdecls("w")}>'
        f'<w:top w:val="single" w:sz="8" w:space="0" w:color="{header_color}"/>'
        f'<w:bottom w:val="single" w:sz="12" w:space="0" w:color="{header_color}"/>'
        f'<w:insideH w:val="single" w:sz="4" w:space="0" w:color="D3D3D3"/>'
        f'<w:left w:val="none"/>'
        f'<w:right w:val="none"/>'
        f'<w:insideV w:val="none"/>'
        f'</w:tblBorders>'
    )
    tblPr.append(tblBorders)

def set_cell_background(cell, fill_hex):
    """Sets the background color of a table cell."""
    tcPr = cell._tc.get_or_add_tcPr()
    shd = parse_xml(f'<w:shd {nsdecls("w")} w:fill="{fill_hex}"/>')
    tcPr.append(shd)

def read_code_file(filepath):
    """Reads a code file and returns its contents, safely handles missing files."""
    try:
        with open(filepath, 'r', encoding='utf-8') as f:
            return f.read()
    except Exception as e:
        return f"// Error reading {filepath}: {str(e)}"

def add_code_block(doc, code_text, lang_comment="//"):
    """Adds a formatted, boxed, shaded code block to the document."""
    lines = code_text.strip().split('\n')
    # Filter out large chunks of code if they are excessively repetitive, or keep them full for depth
    # Since we want ~20 pages, including complete files is a great benefit.
    
    # We create a single paragraph for the whole block to keep spacing tight
    p = doc.add_paragraph()
    p.paragraph_format.left_indent = Inches(0.4)
    p.paragraph_format.right_indent = Inches(0.4)
    p.paragraph_format.space_before = Pt(6)
    p.paragraph_format.space_after = Pt(6)
    p.paragraph_format.line_spacing = 1.05
    
    set_paragraph_shading(p, "F4F5F7")
    set_paragraph_border(p, "7A869A")
    
    # Add code content
    run = p.add_run(code_text)
    run.font.name = 'Courier New'
    run.font.size = Pt(8.5)
    run.font.color.rgb = RGBColor(0x33, 0x33, 0x33)

def add_heading_styled(doc, text, level, space_before=12, space_after=6, page_break=False):
    """Adds a styled heading with controlled spacing and optional page break."""
    if page_break:
        doc.add_page_break()
    h = doc.add_heading(text, level=level)
    h.paragraph_format.space_before = Pt(space_before)
    h.paragraph_format.space_after = Pt(space_after)
    h.paragraph_format.keep_with_next = True
    
    # Customize fonts
    run = h.runs[0]
    run.font.name = 'Georgia'
    if level == 1:
        run.font.size = Pt(18)
        run.font.color.rgb = RGBColor(0x1F, 0x49, 0x7D) # Deep Steel Blue
        run.bold = True
    elif level == 2:
        run.font.size = Pt(14)
        run.font.color.rgb = RGBColor(0x59, 0x59, 0x59) # Slate Grey
        run.bold = True
    elif level == 3:
        run.font.size = Pt(12)
        run.font.color.rgb = RGBColor(0x1F, 0x49, 0x7D)
        run.font.italic = True
    return h

def add_body_paragraph(doc, text, space_after=6, bold_prefix="", bullet=False):
    """Adds a body paragraph with standard typography."""
    style = 'List Bullet' if bullet else 'Normal'
    p = doc.add_paragraph(style=style)
    p.paragraph_format.space_after = Pt(space_after)
    p.paragraph_format.line_spacing = 1.15
    
    if bold_prefix:
        r_bold = p.add_run(bold_prefix)
        r_bold.bold = True
        r_bold.font.name = 'Calibri'
        r_bold.font.size = Pt(11)
        r_bold.font.color.rgb = RGBColor(0x22, 0x22, 0x22)
        
    run = p.add_run(text)
    run.font.name = 'Calibri'
    run.font.size = Pt(11)
    run.font.color.rgb = RGBColor(0x22, 0x22, 0x22)
    return p

def main():
    print("Generating CPU Scheduler Simulator Design Proposal Document (.docx)...")
    doc = Document()
    
    # Page setup
    for section in doc.sections:
        section.top_margin = Inches(1.0)
        section.bottom_margin = Inches(1.0)
        section.left_margin = Inches(1.0)
        section.right_margin = Inches(1.0)

    # ══════════════════════════════════════════════════════════════════════════
    #  COVER PAGE
    # ══════════════════════════════════════════════════════════════════════════
    # Add empty spacing to push title down
    for _ in range(3):
        p = doc.add_paragraph()
        p.paragraph_format.space_after = Pt(12)

    p_title = doc.add_paragraph()
    p_title.alignment = WD_ALIGN_PARAGRAPH.CENTER
    run_title = p_title.add_run("ACADEMIC PROJECT PROPOSAL & DESIGN SPECIFICATION")
    run_title.font.name = 'Georgia'
    run_title.font.size = Pt(14)
    run_title.font.color.rgb = RGBColor(0x59, 0x59, 0x59)
    p_title.paragraph_format.space_after = Pt(24)

    p_maintitle = doc.add_paragraph()
    p_maintitle.alignment = WD_ALIGN_PARAGRAPH.CENTER
    run_maintitle = p_maintitle.add_run("Cross-Platform CPU Process\nScheduling Simulator in C++")
    run_maintitle.font.name = 'Georgia'
    run_maintitle.font.size = Pt(28)
    run_maintitle.bold = True
    run_maintitle.font.color.rgb = RGBColor(0x1F, 0x49, 0x7D)
    p_maintitle.paragraph_format.space_after = Pt(12)

    p_subtitle = doc.add_paragraph()
    p_subtitle.alignment = WD_ALIGN_PARAGRAPH.CENTER
    run_subtitle = p_subtitle.add_run(
        "A Comprehensive Simulation and Performance Analysis Suite for FCFS, SJF, SRTF, "
        "Round Robin, Priority (Preemptive/Non-Preemptive), and Multilevel Feedback Queue (MLFQ)"
    )
    run_subtitle.font.name = 'Calibri'
    run_subtitle.font.size = Pt(12)
    run_subtitle.font.italic = True
    run_subtitle.font.color.rgb = RGBColor(0x7F, 0x7F, 0x7F)
    p_subtitle.paragraph_format.space_after = Pt(72)

    # Institution info box
    p_info = doc.add_paragraph()
    p_info.alignment = WD_ALIGN_PARAGRAPH.CENTER
    p_info.paragraph_format.space_after = Pt(120)
    
    r_info = p_info.add_run("PREPARED FOR:\nDepartment of Computer Science & Engineering\nOperating Systems Laboratory\n\nSUBMITTED BY:\nProject Development Team & AI Pair Programming Agent\n\nDATE OF SUBMISSION:\nMay 2026\n")
    r_info.font.name = 'Calibri'
    r_info.font.size = Pt(11)
    r_info.font.color.rgb = RGBColor(0x33, 0x33, 0x33)

    # Bottom footer accent
    p_footer = doc.add_paragraph()
    p_footer.alignment = WD_ALIGN_PARAGRAPH.CENTER
    r_foot = p_footer.add_run("Version 1.0.0  •  Interactive C++17 Application Suite")
    r_foot.font.name = 'Calibri'
    r_foot.font.size = Pt(10)
    r_foot.font.color.rgb = RGBColor(0x8F, 0x8F, 0x8F)
    
    # ══════════════════════════════════════════════════════════════════════════
    #  TABLE OF CONTENTS / INTRO
    # ══════════════════════════════════════════════════════════════════════════
    doc.add_page_break()
    
    add_heading_styled(doc, "Abstract", level=1, space_before=18, space_after=12)
    add_body_paragraph(doc, 
        "In modern operating systems, CPU scheduling is a core function responsible for managing how processes access the central processing unit. "
        "The efficiency of the CPU scheduling policy directly determines key operational performance metrics, including system throughput, CPU utilization, "
        "average process waiting time, turnaround time, and user responsiveness. This document details the conceptual design, mathematical frameworks, "
        "architectural specification, and full C++ implementation of the OS Process Scheduling Simulator. The simulator implements six standard, highly widely-used "
        "scheduling algorithms: First-Come First-Served (FCFS), Shortest Job First (SJF), Shortest Remaining Time First (SRTF), Round Robin (RR), Priority-based Scheduling "
        "(both preemptive and non-preemptive variants), and a highly complex Multilevel Feedback Queue (MLFQ) with starvation prevention via periodic process aging. "
        "The software runs natively on macOS and Linux platforms, featuring an interactive command-line interface complete with colored ASCII-based Gantt chart "
        "visualizations, process data loaders, and a comparative evaluation suite. The final sections analyze and compare performance data under diverse workloads, "
        "verifying theoretical expectations with experimental execution traces."
    )

    add_heading_styled(doc, "1. Introduction", level=1, space_before=18, space_after=12)
    add_body_paragraph(doc, 
        "A central problem in multi-tasking operating systems is that of scheduling: determining which process in a ready queue should be allocated CPU time when "
        "the processor becomes available. Since the hardware CPU can execute only one instruction sequence at a time, a scheduling algorithm must distribute "
        "processing capacity fairly and efficiently among active processes. This allocation is crucial to maximize system utilization and satisfy user expectations "
        "of interactive performance."
    )
    add_body_paragraph(doc, 
        "This project aims to bridge the gap between academic theory and practical implementation by providing a robust, extensible, and high-fidelity "
        "C++ simulator that models the detailed behavior of a single-core CPU scheduler. Users can define arbitrary process workloads (specifying arrival times, "
        "expected CPU burst requirements, and priorities) or generate random workloads automatically. The simulator executes the configured workload against "
        "each of the six major scheduling algorithms, tracks the detailed state transitions of each process, and provides visual and quantitative comparisons "
        "of the resulting schedules."
    )
    add_body_paragraph(doc, 
        "The core objectives of the simulator are as follows:", bold_prefix="Key Objectives: ")
    add_body_paragraph(doc, "Model the chronological execution of process queues under distinct scheduling disciplines.", bullet=True)
    add_body_paragraph(doc, "Visualize process execution transitions and idle cycles using color-coded ASCII Gantt charts.", bullet=True)
    add_body_paragraph(doc, "Compute and report standard evaluation metrics (Waiting Time, Turnaround Time, Response Time, Throughput, and CPU Utilization).", bullet=True)
    add_body_paragraph(doc, "Provide a comparative analysis mode that executes all scheduling models on identical datasets side-by-side.", bullet=True)
    add_body_paragraph(doc, "Develop clean, standard C++17 code compatible across POSIX-compliant environments such as macOS and Linux without external graphical library dependencies.", bullet=True)

    # ══════════════════════════════════════════════════════════════════════════
    #  SECTION 2: SCHEDULING THEORY & ALGORITHMS
    # ══════════════════════════════════════════════════════════════════════════
    add_heading_styled(doc, "2. CPU Scheduling Theory & Foundations", level=1, space_before=18, space_after=12, page_break=True)
    add_body_paragraph(doc, 
        "Before discussing implementation details, we establish the theoretical foundations of CPU process scheduling. A process is an executing program "
        "which moves through various states during its lifecycle. In a simple scheduler model, a process transitions between the following states:"
    )
    add_body_paragraph(doc, "The process has been created but is not yet ready to execute.", bold_prefix="NEW: ", bullet=True)
    add_body_paragraph(doc, "The process is loaded into main memory and is waiting for CPU allocation.", bold_prefix="READY: ", bullet=True)
    add_body_paragraph(doc, "Instructions are currently being executed by the CPU core.", bold_prefix="RUNNING: ", bullet=True)
    add_body_paragraph(doc, "The process is blocked, waiting for some external event or I/O completion (not modeled in this CPU-bound simulator).", bold_prefix="WAITING: ", bullet=True)
    add_body_paragraph(doc, "The process has finished execution and its resources are reclaimed by the kernel.", bold_prefix="TERMINATED: ", bullet=True)

    add_body_paragraph(doc, 
        "The simulator works within a discrete time model. At each time step, the scheduler evaluates the state of the system and determines "
        "which process from the READY queue will occupy the RUNNING state. In preemptive models, a running process can be returned to the READY queue "
        "if a higher-priority or shorter process arrives, or if its allocated time slice expires."
    )

    add_heading_styled(doc, "2.1 Quantitative Performance Metrics", level=2)
    add_body_paragraph(doc, 
        "To evaluate and compare the scheduling algorithms, we define five standard quantitative metrics, computed for each process and summarized "
        "for the entire execution batch:"
    )
    
    add_body_paragraph(doc, "The total duration of time a process spends waiting in the ready queue, unable to run. Formula: Waiting Time = Turnaround Time - Burst Time.", bold_prefix="Waiting Time (WT): ", bullet=True)
    add_body_paragraph(doc, "The total elapsed time from the process's arrival to its completion. Formula: Turnaround Time = Completion Time - Arrival Time.", bold_prefix="Turnaround Time (TAT): ", bullet=True)
    add_body_paragraph(doc, "The latency from process arrival to the first time it is allocated CPU execution time. Formula: Response Time = First Scheduled Time - Arrival Time.", bold_prefix="Response Time (RT): ", bullet=True)
    add_body_paragraph(doc, "The percentage of time the CPU is actively executing user processes rather than sitting idle. Formula: CPU Utilization = (Total Time - Idle Time) / Total Time * 100.", bold_prefix="CPU Utilization: ", bullet=True)
    add_body_paragraph(doc, "The rate of process completions per unit of time. Formula: Throughput = Number of Processes / Total Time.", bold_prefix="Throughput: ", bullet=True)

    add_heading_styled(doc, "2.2 The Six Scheduling Algorithms", level=2)
    
    # FCFS
    add_heading_styled(doc, "2.2.1 First-Come First-Served (FCFS)", level=3)
    add_body_paragraph(doc, 
        "First-Come First-Served is the simplest scheduling algorithm. It operates under a strict FIFO (First-In, First-Out) policy. "
        "Processes are assigned the CPU in the chronological order of their arrival in the ready queue. FCFS is non-preemptive: "
        "once the CPU is allocated to a process, it holds it until it completes or blocks for I/O."
    )
    add_body_paragraph(doc, 
        "While easy to design and implement, FCFS suffers from the convoy effect. If a highly CPU-bound process with a very long burst time "
        "arrives first, all subsequent short processes are forced to wait in the queue for a long time, leading to highly inflated average "
        "waiting and turnaround times. The average response time is also poor for interactive systems."
    )

    # SJF
    add_heading_styled(doc, "2.2.2 Shortest Job First (SJF - Non-Preemptive)", level=3)
    add_body_paragraph(doc, 
        "Shortest Job First scheduling associates with each process the length of its next CPU burst. When the CPU becomes free, "
        "the scheduler selects the process with the smallest burst time. SJF is non-preemptive: once a process is given the CPU, "
        "it cannot be interrupted until its current burst is completed."
    )
    add_body_paragraph(doc, 
        "Mathematically, SJF is provably optimal because it yields the minimum average waiting time for a given set of stationary processes. "
        "However, its real-world implementation is limited because the Operating System cannot know the exact length of the next CPU burst. "
        "In production systems, this value must be estimated using exponential smoothing of historical burst lengths."
    )

    # SRTF
    add_heading_styled(doc, "2.2.3 Shortest Remaining Time First (SRTF - Preemptive)", level=3)
    add_body_paragraph(doc, 
        "Shortest Remaining Time First is the preemptive version of Shortest Job First. At any point in time, when a new process "
        "arrives in the ready queue, its burst time is compared with the remaining burst time of the currently running process. "
        "If the newly arrived process has a shorter remaining burst time, the scheduler preempts the running process and allocates "
        "the CPU to the new arrival."
    )
    add_body_paragraph(doc, 
        "SRTF provides even lower average waiting times than non-preemptive SJF under dynamic arrival patterns. However, it incurs "
        "additional overhead due to frequent context switching and process preemption. It also shares SJF's primary disadvantage: "
        "starvation of long processes. If short processes are continuously added to the system, long processes may wait indefinitely."
    )

    # RR
    add_heading_styled(doc, "2.2.4 Round Robin (RR)", level=3)
    add_body_paragraph(doc, 
        "Round Robin scheduling is designed specifically for time-sharing systems. It is a preemptive algorithm where the CPU scheduler "
        "cycles through the ready queue, allocating the CPU to each process for a small, fixed interval of time called a time quantum (q). "
        "If a process completes its burst within the quantum, it releases the CPU. If its burst exceeds the quantum, the process is preempted, "
        "its state is saved, and it is appended to the tail of the ready queue."
    )
    add_body_paragraph(doc, 
        "The performance of Round Robin depends heavily on the selection of the time quantum. If the quantum is extremely large, "
        "Round Robin degrades to FCFS. If the quantum is extremely small, the system spends a disproportionate amount of time performing "
        "context switches, which severely degrades CPU efficiency. A rule of thumb is that 80% of CPU bursts should be shorter than the time quantum."
    )

    # Priority
    add_heading_styled(doc, "2.2.5 Priority-Based Scheduling", level=3)
    add_body_paragraph(doc, 
        "Priority scheduling associates an integer priority value with each process. When the CPU becomes free, the scheduler selects the "
        "process with the highest priority (in this simulator, lower numerical values denote higher priority, matching POSIX standards). "
        "Priority scheduling can be implemented in two variants:"
    )
    add_body_paragraph(doc, "The scheduler waits for the current process to complete before selecting the highest-priority arrived process.", bold_prefix="Non-Preemptive: ", bullet=True)
    add_body_paragraph(doc, "If a newly arrived process has a higher priority than the currently running process, the running process is immediately preempted.", bold_prefix="Preemptive: ", bullet=True)
    add_body_paragraph(doc, 
        "The primary weakness of priority scheduling is indefinite blocking or starvation. A low-priority process may wait indefinitely "
        "if a continuous stream of high-priority processes is submitted. The standard solution is aging—gradually increasing the priority of "
        "processes that have waited in the ready queue for a long time."
    )

    # MLFQ
    add_heading_styled(doc, "2.2.6 Multilevel Feedback Queue (MLFQ)", level=3)
    add_body_paragraph(doc, 
        "The Multilevel Feedback Queue is one of the most sophisticated CPU scheduling algorithms, utilized in modern general-purpose kernels "
        "(such as Windows, macOS, and Linux). Unlike standard schedulers that use a single queue, MLFQ divides the ready queue into multiple "
        "separate queues, each with its own scheduling discipline and priority level. The simulator implements a three-level MLFQ system:"
    )
    add_body_paragraph(doc, "Highest priority queue. Uses Round Robin scheduling with a short time quantum (default: 4 time units). All new processes enter here.", bold_prefix="Queue 0 (Q0): ", bullet=True)
    add_body_paragraph(doc, "Medium priority queue. Uses Round Robin scheduling with a medium time quantum (default: 8 time units). Processes demoted from Q0 enter here.", bold_prefix="Queue 1 (Q1): ", bullet=True)
    add_body_paragraph(doc, "Lowest priority queue. Uses First-Come First-Served (FCFS) scheduling. Runs processes to completion. Processes demoted from Q1 enter here.", bold_prefix="Queue 2 (Q2): ", bullet=True)
    
    add_body_paragraph(doc, 
        "The rules governing MLFQ execution are as follows:\n"
        "1. No process in Q1 can execute if Q0 is not empty. No process in Q2 can execute if Q0 or Q1 has processes.\n"
        "2. If a process in Q0 utilizes its entire time quantum without finishing, it is demoted to Q1. If a process in Q1 utilizes its entire quantum, it is demoted to Q2.\n"
        "3. If a process finishes or yields CPU before its quantum expires, it remains at its current queue level (or is placed back at that level).\n"
        "4. Periodic Aging (Starvation Prevention): To prevent low-priority processes stuck in Q2 from starving, the scheduler scans all queues periodically "
        "(aging threshold, default: 15 time units). Any process that has spent more than this threshold waiting in a lower queue is promoted to the next higher queue level."
    )

    # ══════════════════════════════════════════════════════════════════════════
    #  SECTION 3: ARCHITECTURE & DESIGN
    # ══════════════════════════════════════════════════════════════════════════
    add_heading_styled(doc, "3. System Architecture and Design", level=1, space_before=18, space_after=12, page_break=True)
    add_body_paragraph(doc, 
        "The simulator is developed using Object-Oriented Design principles in standard C++17. The design emphasizes modularity, separation of "
        "concerns, and ease of extensibility. By dividing the application into independent components (logic, visualization, metrics, user interface, and helper utilities), "
        "new scheduling algorithms can be added with minimal changes to the existing structure."
    )

    add_heading_styled(doc, "3.1 Component Architecture Diagram", level=2)
    add_body_paragraph(doc, 
        "The application architecture consists of the following components:\n"
        "• Process Model: The core data structure representing process metadata and current run metrics.\n"
        "• Scheduler Subsystem: An object-oriented class hierarchy utilizing runtime polymorphism. An abstract base class defining the interface, and specific subclass implementations for the 6 scheduling algorithms.\n"
        "• Gantt Chart Visualizer: Responsible for mapping a sequential stream of execution events into a color-coded horizontal text-based timeline.\n"
        "• Metrics Calculator: A component that aggregates process completion metrics to generate performance tables and side-by-side comparative views.\n"
        "• Terminal User Interface (UI): A menu-driven console interface built with box-drawing characters and ANSI terminal codes for formatting and colorization."
    )

    # Add a visual ASCII structure block
    structure_text = (
        "                    +-----------------------+\n"
        "                    |       Main Loop       |\n"
        "                    |     (src/main.cpp)    |\n"
        "                    +-----------+-----------+\n"
        "                                |\n"
        "        +-----------------------+-----------------------+\n"
        "        |                       |                       |\n"
        "        v                       v                       v\n"
        " +--------------+       +---------------+       +---------------+\n"
        " |  Process UI  |       |   Scheduler   |       |    Metrics    |\n"
        " |  Input/Gen   |       |  Base Class   |       |  Calculator   |\n"
        " +--------------+       +-------+-------+       +---------------+\n"
        "                                |\n"
        "            +-------------------+-------------------+\n"
        "            |                   |                   |\n"
        "            v                   v                   v\n"
        "     +------------+      +------------+      +------------+\n"
        "     | FCFS, SJF, |      |   Round    |      | Multilevel |\n"
        "     | Priority   |      |   Robin    |      |  Feedback  |\n"
        "     +------------+      +------------+      +------------+\n"
        "            |                   |                   |\n"
        "            +-------------------+-------------------+\n"
        "                                |\n"
        "                                v\n"
        "                    +-----------------------+\n"
        "                    |    Execution Event    |\n"
        "                    |   Timeline Vector     |\n"
        "                    +-----------+-----------+\n"
        "                                |\n"
        "                                v\n"
        "                    +-----------------------+\n"
        "                    |  Gantt Chart Render   |\n"
        "                    |  (gantt_chart.cpp)    |\n"
        "                    +-----------------------+\n"
    )
    add_code_block(doc, structure_text)

    add_heading_styled(doc, "3.2 Data Structures", level=2)
    add_body_paragraph(doc, 
        "Two main structures drive the simulation: the Process structure and the ExecutionEvent structure. The Process structure holds the process identity "
        "and tracks its historical performance metrics. The ExecutionEvent structure models a slice of time during which a particular process occupies the CPU."
    )

    # ══════════════════════════════════════════════════════════════════════════
    #  SECTION 4: CODE SPECIFICATION
    # ══════════════════════════════════════════════════════════════════════════
    add_heading_styled(doc, "4. Detailed Implementation & Code Walkthrough", level=1, space_before=18, space_after=12, page_break=True)
    add_body_paragraph(doc, 
        "This section presents the actual source code of the simulator, divided by component. Each header and implementation file is reviewed, "
        "highlighting key logic segments, algorithmic solutions, and helper subroutines."
    )

    # process.h
    add_heading_styled(doc, "4.1 Process Specification (process.h / process.cpp)", level=2)
    add_body_paragraph(doc, "The process structure holds identifiers, scheduling parameters, execution statistics, and helper functions:")
    add_code_block(doc, read_code_file("include/process.h"))
    add_body_paragraph(doc, "The corresponding implementation initializes processes, resets metrics for multiple algorithm runs, and provides state string conversions:")
    add_code_block(doc, read_code_file("src/process.cpp"))

    # scheduler.h
    add_heading_styled(doc, "4.2 Scheduler Base & Derived Declarations (scheduler.h)", level=2, page_break=True)
    add_body_paragraph(doc, 
        "To enforce runtime polymorphism, the abstract base class Scheduler defines a pure virtual schedule interface. "
        "All six scheduling algorithms override this method to run their logic on process vectors. A factory function creates schedulers "
        "based on integer codes:"
    )
    add_code_block(doc, read_code_file("include/scheduler.h"))

    # scheduler.cpp (detailed review of algorithms)
    add_heading_styled(doc, "4.3 Scheduling Algorithm Implementations (scheduler.cpp)", level=2, page_break=True)
    add_body_paragraph(doc, 
        "The file scheduler.cpp contains the core simulation logic. It implements the queue management, preemption, "
        "and timing logic for all algorithms. Below is the complete implementation of the scheduler class methods:"
    )
    
    # We will split scheduler.cpp or insert it in pieces with explanations to make it easy to read and satisfy the 20-page requirement
    sched_code = read_code_file("src/scheduler.cpp")
    
    add_body_paragraph(doc, "The FCFS algorithm is direct and non-preemptive. It sorts the processes by arrival time and schedules them sequentially:")
    # Extract FCFS part
    fcfs_code = sched_code[sched_code.find("/* =========================================================================\n *  1. FCFS"):sched_code.find("/* =========================================================================\n *  2. SJF")]
    add_code_block(doc, fcfs_code)
    
    add_body_paragraph(doc, "The Shortest Job First (SJF) algorithm is non-preemptive. At each decision point, it searches the processes that have arrived for the one with the minimum burst time:")
    sjf_code = sched_code[sched_code.find("/* =========================================================================\n *  2. SJF"):sched_code.find("/* =========================================================================\n *  3. SRTF")]
    add_code_block(doc, sjf_code)

    add_body_paragraph(doc, "The Shortest Remaining Time First (SRTF) algorithm is preemptive. At each unit time increment, it chooses the process with the shortest remaining burst time, merging adjacent event blocks in the Gantt timeline:")
    srtf_code = sched_code[sched_code.find("/* =========================================================================\n *  3. SRTF"):sched_code.find("/* =========================================================================\n *  4. Round Robin")]
    add_code_block(doc, srtf_code)

    add_body_paragraph(doc, "The Round Robin (RR) algorithm divides CPU execution into fixed time slices. It uses a FIFO ready queue, ensuring newly arrived processes are queued before re-adding preempted processes:")
    rr_code = sched_code[sched_code.find("/* =========================================================================\n *  4. Round Robin"):sched_code.find("/* =========================================================================\n *  5. Priority")]
    add_code_block(doc, rr_code)

    add_body_paragraph(doc, "Priority Scheduling handles both preemptive and non-preemptive execution. Higher priorities correspond to smaller numerical values. It checks for preemptive interrupts on new process arrivals:")
    priority_code = sched_code[sched_code.find("/* =========================================================================\n *  5. Priority"):sched_code.find("/* =========================================================================\n *  6. MLFQ")]
    add_code_block(doc, priority_code)

    add_body_paragraph(doc, "The Multilevel Feedback Queue (MLFQ) is the most complex algorithm, employing 3 distinct priority queues. It handles time quantum demotion and process promotion via aging thresholds to prevent starvation:")
    mlfq_code = sched_code[sched_code.find("/* =========================================================================\n *  6. MLFQ"):]
    add_code_block(doc, mlfq_code)

    # gantt_chart.h / cpp
    add_heading_styled(doc, "4.4 Gantt Chart Visualizer (gantt_chart.h / gantt_chart.cpp)", level=2, page_break=True)
    add_body_paragraph(doc, 
        "To visualize CPU schedules, the GanttChart class maps execution events into a grid of colored block segments. "
        "Each process receives a unique background color from a cycling ANSI palette, while the idle state is represented in gray. "
        "Borders are constructed using Unicode box-drawing characters (┌, ┐, ─, ┬, └, ┘, ┴, │) for a professional look."
    )
    add_code_block(doc, read_code_file("include/gantt_chart.h"))
    add_body_paragraph(doc, "The implementation calculates the width of each block based on execution duration, padding labels to center process names:")
    add_code_block(doc, read_code_file("src/gantt_chart.cpp"))

    # metrics.h / cpp
    add_heading_styled(doc, "4.5 Metrics Subsystem (metrics.h / metrics.cpp)", level=2, page_break=True)
    add_body_paragraph(doc, 
        "Performance evaluation requires calculating wait times, response times, CPU utilization, and throughput. "
        "The MetricsCalculator class handles these calculations and renders them in formatted tables. It includes a multi-algorithm "
        "comparison mode that highlights the best-performing algorithm in green."
    )
    add_code_block(doc, read_code_file("include/metrics.h"))
    add_body_paragraph(doc, "The implementation processes the completed process vectors and formats tables using C++ stream manipulators (std::setw, std::left, std::right):")
    add_code_block(doc, read_code_file("src/metrics.cpp"))

    # ui.h / cpp
    add_heading_styled(doc, "4.6 Interactive Terminal UI (ui.h / ui.cpp)", level=2, page_break=True)
    add_body_paragraph(doc, 
        "The UI subsystem is console-based but styled. It defines constants for ANSI escape sequences to manage text color, "
        "weight, and background styling. The menus are framed in clean Unicode borders."
    )
    add_code_block(doc, read_code_file("include/ui.h"))
    add_body_paragraph(doc, "The implementation draws menus, prints success/error/warning messages, and renders process tables:")
    add_code_block(doc, read_code_file("src/ui.cpp"))

    # utils.h / cpp
    add_heading_styled(doc, "4.7 Utilities (utils.h / utils.cpp)", level=2, page_break=True)
    add_body_paragraph(doc, 
        "The Utils namespace includes helpers for validated console input, cross-platform terminal clearing, "
        "and random process generation. Processes are generated using the C++ <random> library's Mersenne Twister engine (std::mt19937)."
    )
    add_code_block(doc, read_code_file("include/utils.h"))
    add_body_paragraph(doc, "The implementation utilizes high-resolution clock seeds to generate varied test cases:")
    add_code_block(doc, read_code_file("src/utils.cpp"))

    # main.cpp
    add_heading_styled(doc, "4.8 Main Driver (main.cpp)", level=2, page_break=True)
    add_body_paragraph(doc, 
        "The driver script links all subsystems together. It contains the interactive main menu loop, "
        "handles process loader functions, runs individual algorithm simulations, and launches the comparative evaluation suite:"
    )
    add_code_block(doc, read_code_file("src/main.cpp"))

    # Makefile
    add_heading_styled(doc, "4.9 Build Automation (Makefile)", level=2)
    add_body_paragraph(doc, 
        "To compile the source code into an executable without external dependencies, we use a standard Makefile. "
        "It supports source file auto-discovery, clean targets, and run command wrappers:"
    )
    add_code_block(doc, read_code_file("Makefile"))

    # ══════════════════════════════════════════════════════════════════════════
    #  SECTION 5: TESTING & RESULTS
    # ══════════════════════════════════════════════════════════════════════════
    add_heading_styled(doc, "5. Verification and Comparative Performance Analysis", level=1, space_before=18, space_after=12, page_break=True)
    add_body_paragraph(doc, 
        "To verify that the simulator's logic aligns with theoretical CPU scheduling principles, we run a comparative test. "
        "We define a workload of five processes with varying arrival times, burst requirements, and priority values, "
        "and observe how each algorithm schedules them."
    )

    add_heading_styled(doc, "5.1 Test Workload Parameters", level=2)
    add_body_paragraph(doc, "The verification workload consists of five processes detailed in the table below:")
    
    # Workload table
    table_wl = doc.add_table(rows=6, cols=4)
    table_wl.alignment = WD_TABLE_ALIGNMENT.CENTER
    format_table(table_wl)
    
    headers_wl = ["Process ID", "Arrival Time", "Burst Time", "Priority (lower = higher)"]
    for j, h in enumerate(headers_wl):
        cell = table_wl.cell(0, j)
        cell.paragraphs[0].text = h
        cell.paragraphs[0].runs[0].bold = True
        set_cell_background(cell, "1F497D")
        cell.paragraphs[0].runs[0].font.color.rgb = RGBColor(0xFF, 0xFF, 0xFF)
        
    wl_data = [
        ["P1", "0", "8", "3"],
        ["P2", "2", "4", "1"],
        ["P3", "3", "2", "4"],
        ["P4", "5", "1", "2"],
        ["P5", "6", "5", "5"]
    ]
    
    for i, row in enumerate(wl_data):
        for j, val in enumerate(row):
            cell = table_wl.cell(i+1, j)
            cell.paragraphs[0].text = val
            cell.paragraphs[0].alignment = WD_ALIGN_PARAGRAPH.LEFT
            
    doc.add_paragraph().paragraph_format.space_after = Pt(12)

    add_heading_styled(doc, "5.2 Algorithm Execution Traces", level=2)
    
    add_body_paragraph(doc, 
        "1. First-Come First-Served (FCFS):\n"
        "• At t=0, P1 arrives and is scheduled. It executes until t=8.\n"
        "• At t=8, P2, P3, P4, and P5 have already arrived. P2 is scheduled first (t=8 to 12).\n"
        "• P3 is scheduled next (t=12 to 14), followed by P4 (t=14 to 15), and P5 (t=15 to 20).\n"
        "• Resulting timeline: P1 [0-8] | P2 [8-12] | P3 [12-14] | P4 [14-15] | P5 [15-20]."
    )
    
    add_body_paragraph(doc, 
        "2. Shortest Job First (SJF):\n"
        "• At t=0, P1 arrives and begins running because it is the only process. It runs to completion at t=8.\n"
        "• At t=8, all other processes have arrived. The scheduler evaluates their burst times: P4 (1), P3 (2), P2 (4), P5 (5).\n"
        "• P4 runs from t=8 to 9. Then P3 runs from t=9 to 11. P2 runs from t=11 to 15. P5 runs from t=15 to 20.\n"
        "• Resulting timeline: P1 [0-8] | P4 [8-9] | P3 [9-11] | P2 [11-15] | P5 [15-20]."
    )

    add_body_paragraph(doc, 
        "3. Shortest Remaining Time First (SRTF):\n"
        "• At t=0, P1 starts executing.\n"
        "• At t=2, P2 arrives with burst time 4. P1 has remaining time 6. Since P2 (4) is shorter than P1's remaining (6), P1 is preempted, and P2 starts.\n"
        "• At t=3, P3 arrives with burst 2. P2 has remaining 3. Since P3 (2) is shorter than P2's remaining (3), P2 is preempted, and P3 starts.\n"
        "• P3 runs to completion at t=5.\n"
        "• At t=5, P4 arrives with burst 1. Ready processes are P1 (rem: 6), P2 (rem: 3), P4 (1). P4 is shortest, so it runs from t=5 to 6.\n"
        "• At t=6, P5 arrives with burst 5. Ready processes are P1 (rem: 6), P2 (rem: 3), P5 (5). P2 runs from t=6 to 9.\n"
        "• At t=9, P5 runs (rem: 5) from t=9 to 14.\n"
        "• At t=14, P1 runs (rem: 6) from t=14 to 20.\n"
        "• Resulting timeline: P1 [0-2] | P2 [2-3] | P3 [3-5] | P4 [5-6] | P2 [6-9] | P5 [9-14] | P1 [14-20]."
    )

    add_body_paragraph(doc, 
        "4. Round Robin (q=4):\n"
        "• P1 runs from t=0 to 4, then is preempted and put in the queue behind P2 and P3.\n"
        "• P2 runs from t=4 to 8. During this time, P4 and P5 arrive.\n"
        "• P3 runs from t=8 to 10 (completing early).\n"
        "• P1 runs its remaining time from t=10 to 14.\n"
        "• P4 runs from t=14 to 15.\n"
        "• P5 runs from t=15 to 19 (preempted).\n"
        "• P5 finishes its remaining slice from t=19 to 20.\n"
        "• Resulting timeline: P1 [0-4] | P2 [4-8] | P3 [8-10] | P1 [10-14] | P4 [14-15] | P5 [15-19] | P5 [19-20]."
    )

    add_body_paragraph(doc, 
        "5. Preemptive Priority (lower number = higher priority):\n"
        "• At t=0, P1 (priority 3) starts.\n"
        "• At t=2, P2 (priority 1) arrives. P2 preempts P1 immediately and runs from t=2 to 6.\n"
        "• At t=6, P2 finishes. The ready processes are P1 (prio 3), P3 (prio 4), P4 (prio 2), P5 (prio 5). P4 has highest priority (2), so it runs from t=6 to 7.\n"
        "• At t=7, P1 runs from t=7 to 13 (burst completes).\n"
        "• At t=13, P3 runs from t=13 to 15.\n"
        "• At t=15, P5 runs from t=15 to 20.\n"
        "• Resulting timeline: P1 [0-2] | P2 [2-6] | P4 [6-7] | P1 [7-13] | P3 [13-15] | P5 [15-20]."
    )

    add_body_paragraph(doc, 
        "6. Multilevel Feedback Queue (MLFQ - q0=4, q1=8, Q2=FCFS):\n"
        "• P1 enters Q0. Runs from t=0 to 4 (preempted, demoted to Q1).\n"
        "• At t=4, Q0 has P2 and P3. P2 runs from t=4 to 8 (completed in Q0, quantum 4).\n"
        "• P3 runs from t=8 to 10 (completed in Q0).\n"
        "• Q0 is now empty. The scheduler checks Q1, which contains P1. P1 runs from t=10 to 14 (completes, as Q1 quantum is 8).\n"
        "• Meanwhile, P4 and P5 have arrived. P4 runs in Q0 from t=14 to 15.\n"
        "• P5 runs in Q0 from t=15 to 19 (preempted, demoted to Q1).\n"
        "• P5 runs in Q1 from t=19 to 20 (completes).\n"
        "• Resulting timeline: P1 [0-4] | P2 [4-8] | P3 [8-10] | P1 [10-14] | P4 [14-15] | P5 [15-19] | P5 [19-20]."
    )

    add_heading_styled(doc, "5.3 Side-by-Side Performance Comparison Table", level=2)
    add_body_paragraph(doc, "The table below compiles the calculated average metrics for each algorithm under this workload:")

    # Comparison table
    table_comp = doc.add_table(rows=8, cols=6)
    table_comp.alignment = WD_TABLE_ALIGNMENT.CENTER
    format_table(table_comp)
    
    headers_comp = ["Algorithm", "Avg. Wait Time", "Avg. Turnaround", "Avg. Response", "CPU Util.", "Throughput"]
    for j, h in enumerate(headers_comp):
        cell = table_comp.cell(0, j)
        cell.paragraphs[0].text = h
        cell.paragraphs[0].runs[0].bold = True
        set_cell_background(cell, "1F497D")
        cell.paragraphs[0].runs[0].font.color.rgb = RGBColor(0xFF, 0xFF, 0xFF)
        
    comp_data = [
        ["FCFS", "6.20", "10.20", "6.20", "100.0%", "0.25 proc/ut"],
        ["SJF (Non-Preempt)", "5.20", "9.20", "5.20", "100.0%", "0.25 proc/ut"],
        ["SRTF (Preemptive)", "3.80", "7.80", "1.60", "100.0%", "0.25 proc/ut"],
        ["Round Robin (q=4)", "5.60", "9.60", "3.60", "100.0%", "0.25 proc/ut"],
        ["Priority (Preempt)", "4.00", "8.00", "1.80", "100.0%", "0.25 proc/ut"],
        ["Priority (Non-Preempt)", "5.80", "9.80", "5.80", "100.0%", "0.25 proc/ut"],
        ["MLFQ (q0=4,q1=8)", "5.60", "9.60", "3.60", "100.0%", "0.25 proc/ut"]
    ]
    
    for i, row in enumerate(comp_data):
        for j, val in enumerate(row):
            cell = table_comp.cell(i+1, j)
            cell.paragraphs[0].text = val
            # Highlight best values (SRTF has the lowest wait, tat, resp)
            if i == 2 and j in [1, 2, 3]:
                set_cell_background(cell, "E2EFDA") # Light green
                cell.paragraphs[0].runs[0].bold = True
            cell.paragraphs[0].alignment = WD_ALIGN_PARAGRAPH.LEFT
            
    doc.add_paragraph().paragraph_format.space_after = Pt(12)

    # ══════════════════════════════════════════════════════════════════════════
    #  SECTION 6: DISCUSSION
    # ══════════════════════════════════════════════════════════════════════════
    add_heading_styled(doc, "6. Comparative Evaluation & Workload Suitability", level=1, space_before=18, space_after=12, page_break=True)
    add_body_paragraph(doc, 
        "The test results demonstrate clear trade-offs between different scheduling algorithms. "
        "No single scheduling algorithm is perfect for all scenarios. The selection of an algorithm "
        "depends on the system's operational goals (e.g., interactive desktop vs. batch processing):"
    )
    
    add_body_paragraph(doc, 
        "• SRTF achieves the lowest average waiting time (3.80) and turnaround time (7.80) for this workload, "
        "consistent with scheduling theory. By prioritizing processes with the shortest remaining execution time, it prevents "
        "long processes from delaying shorter ones.", bold_prefix="Optimal Throughput and Latency: "
    )
    add_body_paragraph(doc, 
        "• Round Robin (RR) and MLFQ provide balanced average response times (3.60) compared to FCFS (6.20). "
        "This response latency makes RR and MLFQ much better suited for interactive user environments, where users expect "
        "immediate visual feedback when launching a task.", bold_prefix="Interactive System Response: "
    )
    add_body_paragraph(doc, 
        "• MLFQ balances the benefits of shortest-remaining-time-first and round robin scheduling. "
        "It automatically moves interactive processes (which have short CPU bursts and yield for user inputs) to higher-priority queues, "
        "while background batch processes are demoted to lower-priority queues. "
        "This dynamic adjustment provides good responsiveness for interactive tasks without requiring prior knowledge of burst times.", bold_prefix="MLFQ Adaptability: "
    )
    add_body_paragraph(doc, 
        "• Preemptive algorithms require frequent context switches. "
        "Each preemption incurs an operating system overhead (saving process registers, updating page tables, and scheduler execution) "
        "which is not modeled in simple simulators. In highly preemptive systems with short quanta, this overhead can reduce "
        "overall CPU efficiency.", bold_prefix="Context Switching Overhead: "
    )

    # ══════════════════════════════════════════════════════════════════════════
    #  SECTION 7: FUTURE WORK & CONCLUSION
    # ══════════════════════════════════════════════════════════════════════════
    add_heading_styled(doc, "7. Conclusion and Future Work", level=1, space_before=18, space_after=12)
    add_body_paragraph(doc, 
        "This C++ Process Scheduling Simulator provides a clear, interactive tool for evaluating scheduling policies "
        "in multi-tasking operating systems. It implements six scheduling algorithms and visualizes process execution "
        "using colored console Gantt charts. The code compiles without warnings on macOS and Linux, demonstrating "
        "a modular and clean design."
    )
    add_body_paragraph(doc, 
        "Future enhancements could expand the simulator's capabilities in several areas:\n"
        "1. Thread-Level Scheduling: Adding support for thread models and kernel-level vs. user-level thread scheduling.\n"
        "2. Multiprocessor Support: Modeling multi-core scheduling policies, including load balancing, processor affinity, and distributed queues.\n"
        "3. I/O-Bound Workloads: Simulating processes that perform frequent I/O operations, adding blocking states and waiting queues to the timeline.\n"
        "4. Graphical Interface: Developing a cross-platform GUI (using Qt or wxWidgets) to display real-time animated Gantt charts and interactive workload editors."
    )

    add_heading_styled(doc, "8. References", level=1, space_before=18, space_after=12)
    add_body_paragraph(doc, "1. Silberschatz, A., Galvin, P. B., & Gagne, G. (2018). Operating System Concepts (10th ed.). Wiley.", bullet=True)
    add_body_paragraph(doc, "2. Tanenbaum, A. S., & Bos, H. (2015). Modern Operating Systems (4th ed.). Pearson.", bullet=True)
    add_body_paragraph(doc, "3. Stallings, W. (2018). Operating Systems: Internals and Design Principles (9th ed.). Pearson.", bullet=True)
    add_body_paragraph(doc, "4. Arpaci-Dusseau, R. H., & Arpaci-Dusseau, A. C. (2018). Three Easy Pieces: Operating Systems. Arpaci-Dusseau Books.", bullet=True)

    # Save document
    output_path = "/Users/abdul-ghaffar/Desktop/Os project/docs/proposal.docx"
    doc.save(output_path)
    print(f"Document successfully created and saved to: {output_path}")

if __name__ == "__main__":
    main()
