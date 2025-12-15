import asyncio
import pyautogui

pyautogui.FAILSAFE = True

ESP_IP = "192.168.1.43" # Replace with your ESP's IP
PORT = 1234

THRESH_ON  = 0.65
THRESH_OFF = 0.4
STEP = 20
UPDATE_INTERVAL = 0.001 

ALPHA = 0.1  
target_dx = 0
target_dy = 0
smooth_dx = 0.0
smooth_dy = 0.0
button=0


async def receiver():
    global target_dx, target_dy, button

    reader, _ = await asyncio.open_connection(ESP_IP, PORT)
    print("Connected to ESP")

    while True:
        line = await reader.readline()
        if not line:
            break

        try:
            x, y, z,b = map(float, line.decode().strip().split(","))
            print(x,y,z,b)
        except ValueError:
            continue

        if x > THRESH_ON:
            target_dx = STEP
        elif x < -THRESH_ON:
            target_dx = -STEP
        elif abs(x) < THRESH_OFF:
            target_dx = 0

        if y > THRESH_ON:
            target_dy = STEP
        elif y < -THRESH_ON:
            target_dy = -STEP
        elif abs(y) < THRESH_OFF:
            target_dy = 0
            
        if b==0.0:
            button=1

async def mouse_controller():
    global smooth_dx, smooth_dy,button

    while True:
        
        smooth_dx = ALPHA * target_dx + (1 - ALPHA) * smooth_dx
        smooth_dy = ALPHA * target_dy + (1 - ALPHA) * smooth_dy

        
        if abs(smooth_dx) > 0.5 or abs(smooth_dy) > 0.5:
            pyautogui.moveRel(int(smooth_dx), int(smooth_dy))
        if(button==1):
            button=0
            pyautogui.click(button='left')
            


        await asyncio.sleep(UPDATE_INTERVAL)


async def main():
    await asyncio.gather(
        receiver(),
        mouse_controller()
    )


asyncio.run(main())
