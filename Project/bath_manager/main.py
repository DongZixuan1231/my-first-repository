from fastapi import FastAPI, WebSocket, WebSocketDisconnect
from fastapi.responses import HTMLResponse
from pydantic import BaseModel
import asyncio
import json
from bath_manager import BathManager
""" FastAPIWeb框架，能读懂HTTP请求
    WebSocket建立长连接"""

manager = BathManager() # 创建实例
app = FastAPI()  

class ConnectionManager:
    def __init__(self):  # 一个列表，里面存着所有当前正在看网页的用户的WebSocket连接
        self.active_connections: list[WebSocket] = []

    async def connect(self, websocket: WebSocket):  # 当一个用户打开网页，就把这条线存进列表里
        await websocket.accept()
        self.active_connections.append(websocket)

    def disconnect(self, websocket: WebSocket):  #用户关掉网页，就把他的线从列表里移除
        self.active_connections.remove(websocket)

    async def broadcast(self, message: str):  #广播，遍历列表所有用具，给每一个人都发一条一模一样的消息
        for connection in self.active_connections:
            try:
                await connection.send_text(message)
            except:
                pass

manager_ws = ConnectionManager()

#无限循环，每隔一秒问manager有没有人超时、能不能叫下一个人，如果有结果，立刻通过broadcast告诉所有在线的人
async def background_tick():
    while True:
        timeout_msg = manager.check_timeout()
        if timeout_msg:
            await manager_ws.broadcast(timeout_msg)
        call_msg = manager.call_if_possible()
        if call_msg:
            await manager_ws.broadcast(f"[叫号] {call_msg}")
        await asyncio.sleep(1)

#HTTP接口(API)，服务窗口
class JoinRequest(BaseModel):
    id: str

@app.post("/api/join")#一个装饰器，当有人向服务器发送POST请求到/api/join地址时，执行下面函数
async def api_join(req: JoinRequest):
    success, msg = manager.join_queue(req.id)#提取用户发来的JSON数据包里的id字段
    return {"success": success, "message": msg}#然后调用manager.join_queue，把结果包装成JSON字典返回给浏览器

#其他同样，把网络请求翻译成对manager对象的函数调用
@app.post("/api/confirm")
async def api_confirm(req: JoinRequest):
    success, msg = manager.confirm(req.id)
    return {"success": success, "message": msg}

@app.post("/api/release")
async def api_release(req: JoinRequest):
    success, msg = manager.release(req.id)
    return {"success": success, "message": msg}

@app.get("/api/position")
async def api_position(user_id: str):
    success, msg = manager.get_position(user_id)
    return {"success": success, "message": msg}

# 前端每秒刷新状态
@app.get("/api/status")
async def api_status():
    return manager.get_status()

@app.get("/api/stats")
async def api_stats():
    return {"total_served": manager.total_served, "total_showers": manager.shower_num}

@app.get("/api/timeout_logs")
async def api_timeout_logs():
    return {"logs": manager.get_timeout_logs()}

#WebSocket通道
@app.websocket("/ws")
async def websocket_endpoint(websocket: WebSocket):
    await manager_ws.connect(websocket)
    try:
        while True:
            await websocket.receive_text()#等用户输入
    except WebSocketDisconnect:#关闭网页，disconnect断掉连线
        manager_ws.disconnect(websocket)

@app.on_event("startup")#uvicorn服务器启动完成时自动触发
async def startup_event():
    asyncio.create_task(background_tick())#在后台创建一个独立任务，让while True时钟脉冲跑起来

#HTML渲染
@app.get("/")
async def get_html():
    html_content = """
    <!DOCTYPE html>
    <html>
    <head><title>智能排队系统</title></head>
    <body>
        <h1>澡堂排队系统</h1>   <!-- 去掉“测试界面” -->
        <div id="status">加载中...</div>
        <hr>
        <input id="idInput" placeholder="输入id">   <!-- 改为“输入id” -->
        <button onclick="callApi('/api/join')">排队</button>
        <button onclick="callApi('/api/confirm')">确认进入</button>
        <button onclick="callApi('/api/release')">释放隔间</button>
        <button onclick="fetchPosition()">查位置</button>
        <button onclick="showLogs()"> 查看超时日志</button>
        <div id="logArea" style="display:none; border:1px solid #ccc; padding:10px; max-height:300px; overflow:auto; margin-top:10px;"></div>
        <p id="result"></p>
        <script>
            const ws = new WebSocket(`ws://${location.host}/ws`);
            ws.onmessage = (event) => {
                document.getElementById('status').innerHTML += `<br>[公告] ${event.data}`;
            };
            function callApi(url) {
                const id = document.getElementById('idInput').value;
                fetch(url, {method:'POST', headers:{'Content-Type':'application/json'}, body:JSON.stringify({id:id})})
                .then(r=>r.json()).then(d=>document.getElementById('result').innerText=d.message);
            }
            async function fetchPosition() {
                const id = document.getElementById('idInput').value;
                const r = await fetch(`/api/position?user_id=${id}`);
                const d = await r.json();
                document.getElementById('result').innerText = d.message;
            }
            async function showLogs() {
                const logArea = document.getElementById('logArea');
                if (logArea.style.display === 'block') {
                    logArea.style.display = 'none';
                    logArea.innerHTML = '';
                    return;
                }
                const r = await fetch('/api/timeout_logs');
                const data = await r.json();
                if (data.logs.length === 0) {
                    logArea.innerHTML = '暂无超时记录';
                } else {
                    logArea.innerHTML = data.logs.map(log => `<div>${log}</div>`).join('');
                }
                logArea.style.display = 'block';
            }
            setInterval(async ()=>{
                const r = await fetch('/api/status');
                const d = await r.json();
                let statusHtml = `空闲: ${d.free_showers} | 排队: ${d.queue_size} | 总服务: ${d.total_served}<br>`;

                if (d.current_calling) {
                    statusHtml += `📢 请 ${d.current_calling.id} 在 ${d.current_calling.remain_seconds}s 内前往浴室<br>`;
                    statusHtml += `当前叫号: ${d.current_calling.id} 剩余 ${d.current_calling.remain_seconds}s<br>`;
                } else {
                    statusHtml += `当前无叫号<br>`;
                }

                if (d.last_log) {
                    statusHtml += `${d.last_log}`;
                }

                document.getElementById('status').innerHTML = statusHtml;
            }, 1000);
        </script>
    </body>
    </html>
    """
    return HTMLResponse(content=html_content)