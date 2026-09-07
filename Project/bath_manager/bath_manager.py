from collections import deque
import time
import threading

class User:
    def __init__(self, user_id): #__init__构造函数
        self.id = user_id
        self.start_time = time.time()  # 记录叫号时间

class BathManager:
    def __init__(self, shower_num=60, timeout_sec=5):
        self.shower_num = shower_num
        self.timeout_sec = timeout_sec
        self.queue = deque()          # 排队队列
        self.showers = [None] * shower_num  # List存指向对象的"引用地址"淋浴间列表, None表示空闲
        self.current_calling = None   # 当前被叫号的人 (对应C++ user*)
        self.total_served = 0
        self.last_log = ""   #最新的一条超时公告，显示在网页上
        self.timeout_logs = []  # 存储所有超时日志
        
        # 多线程锁，保证同一时刻只有一个线程
        self.lock = threading.Lock()

    #遍历队列，看这个人排在第几位。enumerate从1开始数，找不到返回0
    def find_position(self, user_id):
        for i, u in enumerate(self.queue, start=1):
            if u.id == user_id:
                return i
        return 0

    #数showers列表里有多少个空位
    def get_free_shower_count(self):
        """对应C++ EmptyShower"""
        return self.showers.count(None)

    def join_queue(self, user_id):
        """对应C++ joinqueue, 返回: (是否成功, 前面人数或错误信息)"""
        """运行到下边这行，尝试获取锁，如果锁被别人拿着，程序等待，直到拿到锁
           拿到锁后执行with下面的缩进代码块
           代码块执行完毕，自动释放锁"""
        with self.lock:  # 防止两个人同时排队导致数据错乱
            if self.find_position(user_id) > 0:
                return False, "请勿重复排队"
            # 检查是否已经在隔间里洗澡
            for s in self.showers:
                if s and s.id == user_id:
                    return False, "您已在淋浴间中"
            
            new_user = User(user_id)
            self.queue.append(new_user)
            pos = len(self.queue)
            return True, f"排队成功，前面还有{pos-1}人"

    def call_if_possible(self):
        """对应C++ tick里的叫号逻辑, 由后台定时器触发"""
        with self.lock:
            # 有空位 且 队列有人 且 当前无叫号
            if self.get_free_shower_count() > 0 and len(self.queue) > 0 and self.current_calling is None:
                user = self.queue[0]  # 看一眼队首
                user.start_time = time.time() # 记录时间，倒计时开始
                self.current_calling = user
                self.current_call_msg = f"📢 请 {user.id} 在 {self.timeout_sec}s 内前往浴室！" 
                return self.current_call_msg
            return None

    def check_timeout(self):
        """对应C++ tick里的超时检查, 返回超时公告字符串, 无则返回None"""
        with self.lock:
            if self.current_calling is None:
                return None
            elapsed = time.time() - self.current_calling.start_time
            if elapsed >= self.timeout_sec:
                user_id = self.current_calling.id
                if len(self.queue) > 0 and self.queue[0].id == user_id:
                    self.queue.popleft()  #踢出队列
                # 记录日志
                """ %Y四位年份 %m两位月份 %d两位日期 %H小时 %M分钟 %S秒"""
                log_time = time.strftime("%Y-%m-%d %H:%M:%S", time.localtime())
                self.last_log = f"[系统]{log_time}|用户{user_id}超时未响应({self.timeout_sec}s),已自动跳过。"
                self.timeout_logs.append(self.last_log)  #存入信息
                """self.timeout_logs是BathManager对象里的一个列表(List)
                    执行append时，超时文字被添加到列表中，保存在云顶中的程序的内存空间里"""
                self.current_calling = None
                self.current_call_msg = ""   # 超时跳过后，清除叫号公告
                return self.last_log
            return None
    def get_timeout_logs(self):
        with self.lock:
            return self.timeout_logs[::-1]   # 反转列表，最近的在最前

    def confirm(self, user_id):
        with self.lock:
            if self.current_calling is None:
                return False, "当前无叫号，无法确认"
            if user_id != self.current_calling.id:
                return False, "ID不匹配，请重新输入"
            
            # 找一个空闲隔间
            for i in range(self.shower_num):
                if self.showers[i] is None:
                    self.showers[i] = self.current_calling
                    self.total_served += 1  # 服务人数+1
                    # 从队列移除
                    if len(self.queue) > 0 and self.queue[0].id == user_id:
                        self.queue.popleft()  # 把他从队列头部移除
                    self.current_calling = None
                    self.current_call_msg = ""   # 确认进入后，清除叫号公告
                    return True, f"请进入{i+1}号淋浴间"
            return False, "系统错误：无空闲隔间"

    def release(self, user_id):
        """对应C++ release, 返回是否成功及信息"""
        with self.lock:
            for i in range(self.shower_num):
                if self.showers[i] and self.showers[i].id == user_id:
                    self.showers[i] = None
                    return True, f"隔间{i+1}释放成功！"
            return False, "未找到该用户，请检查ID是否正确"

    def get_position(self, user_id):
        """对应C++ position"""
        with self.lock:
            pos = self.find_position(user_id)
            if pos == 0:
                return False, "您不在队列中"
            return True, f"您前面还有{pos-1}人"

    def get_status(self):
        """对应C++ showStatus, 返回当前状态字典"""
        with self.lock:
            free = self.get_free_shower_count()
            queue_size = len(self.queue)
            calling_info = None
            remain = 0
            if self.current_calling:
                elapsed = time.time() - self.current_calling.start_time
                remain = max(0, self.timeout_sec - int(elapsed))
                calling_info = {
                    "id": self.current_calling.id,
                    "remain_seconds": remain
                }
            return {
                "free_showers": free,
                "queue_size": queue_size,
                "current_calling": calling_info,
                "last_log": self.last_log,
                "total_served": self.total_served,
            }