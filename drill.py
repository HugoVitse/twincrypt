import time
import sys
import os

# Ton ASCII art (merde.txt)
art = """⠀⠀⠀⠀⣀⣀⣠⣤⢤⡤⣤⠴⣶⠀⠀        ⠀⣶⠦⣤⡤⢤⣤⣄⣀⣀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀
⠀⠀⠀⢾⣩⠯⠓⠙⠉⠋⠙⠁⢹⣿       ⠀⠀⠀⣿⡏⠈⠙⠋⠉⠙⠓⠯⣍⡷⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀
⠀⠀⢀⢿⡇⡤⣄⠀⠀⠀⠀⢠⢞⣻⠀⠀       ⠀⣟⡳⡄⠀⠀⠀⠀⣠⢤⢸⡿⡀⠀⠀⠀⠀⠀⠀⠀⠀⠀
 ⠀⠀⢀⡉⠈⢉⣉⣠⣤⡤⠶⠾⠿⣏⠀⠀⠀⠀⠀⠀⠀⠀⠀⣹⠿⠷⠶⢤⣤⣄⣉⡉⠈⢉⡀⠀⠀⠀
⠀⠀⠀⢿⡟⠙⠉⠁⠀⠀⠀⠀⠀⣻⡄⠀⠀⠀⠀⠀⠀⠀⠀⢠⣟⠀⠀⠀⠀⠀⠈⠉⠙⢻⡿
⠀⠀⠀⠈⢿⡀⠀⠀⠀⠀⠀⠰⣿⣹⡧⠀⠀⠀⠀⠀⠀⠀⠀⢼⣏⣿⠆⠀⠀⠀⠀⠀⢀⡿⠁
⠀   ⠈⣿⡄⣀⣀⣤⣶⣶⣿⠏⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠹⣿⣶⣶⣤⣀⣀⢠⣿⠁⠀
    ⠀⠘⣷⠿⠟⠋⠉⢉⣿⡇⠀ ⠀⠀⠀⠀⠀⠀⠀⠀⠀⢸⣿⡉⠉⠙⠻⠿⣾⠃⠀
⠀     ⠸⣧⠀⢠⣤⠾⠛⠁⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠈⠛⠷⣤⡄⠀⣼⠇⠀
⠀    ⠀⠈⣼⠀⢿⡇⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⢸⡿⠀⣼⠁⠀⠀
⠀     ⠀⣿⣤⡿⠁⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠈⢿⣤⣿"""

def scroll_braille_down(text):
    result = ""
    for c in text:
        if '\u2800' <= c <= '\u28ff':
            val = ord(c) - 0x2800
            new_val = 0
            
            # Décalage ultra-rapide des colonnes braille vers le bas
            if val & 0x01: new_val |= 0x02
            if val & 0x02: new_val |= 0x04
            if val & 0x04: new_val |= 0x40
            if val & 0x40: new_val |= 0x01
            
            if val & 0x08: new_val |= 0x10
            if val & 0x10: new_val |= 0x20
            if val & 0x20: new_val |= 0x80
            if val & 0x80: new_val |= 0x08
            
            result += chr(0x2800 + new_val)
        else:
            result += c
    return result

def animate_drills(duration_seconds=2.0, fps=90):
    # Pré-calcul des frames pour ne pas ralentir la boucle
    frames = [art]
    current_frame = art
    for _ in range(3):
        current_frame = scroll_braille_down(current_frame)
        frames.append(current_frame)
        
    delay = 1.0 / fps
    end_time = time.time() + duration_seconds
    
    # Nettoyage initial de l'écran
    sys.stdout.write('\033[2J')
    
    i = 0
    while time.time() < end_time:
        # \033[H ramène le curseur en haut à gauche instantanément (zéro clignotement)
        sys.stdout.write('\033[H')
        
        # Tremblement agressif de la foreuse
        shake = " " if i % 2 == 0 else ""
        frame_to_print = frames[i % 4]
        vibrating_frame = "\n".join(shake + line for line in frame_to_print.split("\n"))
        
        # Affichage ultra-rapide
        sys.stdout.write(vibrating_frame + '\n')
        sys.stdout.flush()
        
        time.sleep(delay)
        i += 1
        
    # Fin de l'animation
    sys.stdout.write('\033[2J\033[H')
    print(art)
    print(f"\n*Perçage terminé ! (Vitesse de pointe : {fps} FPS)*")

if __name__ == "__main__":
    # Si tu veux changer la vitesse, modifie le paramètre fps ci-dessous (ex: fps=120)
    # J'ai passé la durée à 2 secondes pour que tu aies le temps de l'admirer.
    animate_drills(duration_seconds=2.0, fps=90)
