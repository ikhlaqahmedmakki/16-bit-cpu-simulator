import matplotlib.pyplot as plt
import os

def generate_diagram():
    fig, ax = plt.subplots(figsize=(10, 6))
    ax.axis('off')

    # Draw CPU boundary
    cpu_box = plt.Rectangle((0.1, 0.1), 0.8, 0.8, fill=True, facecolor='#f0f4f8', edgecolor='#1e3a8a', linewidth=3, linestyle='--')
    ax.add_patch(cpu_box)
    ax.text(0.5, 0.85, '16-bit CPU Architecture', fontsize=18, fontweight='bold', ha='center', color='#1e3a8a')

    # Control Unit (PC, IR)
    cu_box = plt.Rectangle((0.15, 0.55), 0.3, 0.22, fill=True, facecolor='#e0e7ff', edgecolor='#3730a3', linewidth=2)
    ax.add_patch(cu_box)
    ax.text(0.3, 0.72, 'Control Unit', fontsize=12, fontweight='bold', ha='center', color='#3730a3')
    ax.text(0.3, 0.65, 'Program Counter (PC)', fontsize=10, ha='center')
    ax.text(0.3, 0.59, 'Instruction Reg (IR)', fontsize=10, ha='center')

    # Registers (R0-R7)
    reg_box = plt.Rectangle((0.55, 0.55), 0.3, 0.22, fill=True, facecolor='#dcfce7', edgecolor='#166534', linewidth=2)
    ax.add_patch(reg_box)
    ax.text(0.7, 0.72, 'General Registers', fontsize=12, fontweight='bold', ha='center', color='#166534')
    ax.text(0.7, 0.63, 'R0 - R7 (16-bit)', fontsize=10, ha='center')

    # ALU
    alu_box = plt.Rectangle((0.35, 0.25), 0.3, 0.2, fill=True, facecolor='#fee2e2', edgecolor='#991b1b', linewidth=2)
    ax.add_patch(alu_box)
    ax.text(0.5, 0.37, 'Arithmetic Logic Unit (ALU)', fontsize=12, fontweight='bold', ha='center', color='#991b1b')
    ax.text(0.5, 0.30, 'ADD / SUB Operations', fontsize=10, ha='center')

    # Memory bus connection
    ax.annotate('', xy=(0.5, 0.1), xytext=(0.5, 0.25),
                arrowprops=dict(facecolor='#475569', edgecolor='#475569', shrink=0.05, width=3, headwidth=8))
    ax.text(0.53, 0.18, 'Memory Bus (256 Bytes)', fontsize=10, color='#475569', fontweight='bold')

    os.makedirs('images', exist_ok=True)
    output_path = os.path.join('images', 'cpu_diagram.png')
    plt.savefig(output_path, dpi=300, bbox_inches='tight')
    print(f"Diagram saved successfully to {output_path}")

if __name__ == '__main__':
    generate_diagram()
