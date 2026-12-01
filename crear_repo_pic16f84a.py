import os

REPO_NAME = "PIC16F84A-Curso-Practico"

ESTRUCTURA_PRACTICAS = {
    "01-Modulo-Setup-y-GPIO": [
        "01-Blink-LED",
        "02-Pulsador-y-Antirrebote",
    ],
    "02-Modulo-Displays-y-Multiplexacion": [
        "01-Display-7-Segmentos",
        "02-Contador-Multiplexado-2Digitos",
        "03-Display-LCD-16x2-4Bits",
    ],
    "03-Modulo-Interrupciones-y-Timer0": [
        "01-Interrupcion-Externa-RB0",
        "02-Interrupcion-Cambio-RB4-RB7",
        "03-Base-Tiempo-Exacta-Timer0",
    ],
    "04-Modulo-PWM-Software-y-EEPROM": [
        "01-Control-Brillo-Servo-PWM-Soft",
        "02-Memoria-No-Volatil-EEPROM",
    ],
    "05-Proyecto-Integrador": [
        "01-Cerradura-Electronica-EEPROM",
    ],
}

GITIGNORE_CONTENT = """# Archivos temporales de compilación CCS C y MPLAB
*.o
*.obj
*.lst
*.err
*.sym
*.tre
*.sta
*.esym
*.ccspjt
*.pjt
*.bak

# Archivos temporales de Proteus y Fritzing
*.pdsbak
*.DBK
Last Loaded *.DBK
*~

# Sistema operativo
.DS_Store
Thumbs.db
"""

def crear_archivo(ruta, contenido=""):
    os.makedirs(os.path.dirname(ruta), exist_ok=True)
    with open(ruta, "w", encoding="utf-8") as f:
        f.write(contenido)

def main():
    os.makedirs(REPO_NAME, exist_ok=True)

    # .gitignore y recursos base
    crear_archivo(os.path.join(REPO_NAME, ".gitignore"), GITIGNORE_CONTENT.strip() + "\n")
    os.makedirs(os.path.join(REPO_NAME, "00-Recursos-y-Hardware", "Placa-Entrenadora-THT"), exist_ok=True)
    crear_archivo(
        os.path.join(REPO_NAME, "00-Recursos-y-Hardware", "CheatSheet-PIC16F84A.md"),
        "# Cheat Sheet Técnico - PIC16F84A\n\n*(Pegar aquí la guía de referencia rápida)*\n"
    )

    # Módulos y subcarpetas estándar
    for modulo, practicas in ESTRUCTURA_PRACTICAS.items():
        for practica in practicas:
            base_practica = os.path.join(REPO_NAME, modulo, practica)
            for sub in ["plantilla", "solucion", "simulacion"]:
                ruta_sub = os.path.join(base_practica, sub)
                os.makedirs(ruta_sub, exist_ok=True)
                crear_archivo(os.path.join(ruta_sub, ".gitkeep"), "")

            crear_archivo(
                os.path.join(base_practica, "README.md"),
                f"# {practica}\n\n## 🎯 Objetivo\nCompletar descripción de la práctica.\n\n"
                "## 🔌 Conexiones\n- **RB0:** Salida / Entrada principal\n- **MCLR (Pin 4):** Pull-up 10kΩ a +5V\n"
            )

    print(f"Repositorio '{REPO_NAME}' creado con éxito. Ejecutá 'git init' dentro de la carpeta.")

if __name__ == "__main__":
    main()