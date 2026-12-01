#pragma once

// 在独立 FreeRTOS 任务中调用；函数内部循环处理 HTTP 客户端请求。
void StartBootstrapHttpServer();
