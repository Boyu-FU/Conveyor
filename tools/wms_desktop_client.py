#!/usr/bin/env python3
"""Bootstrap WMS 桌面端验证脚本：先于 MCU 验证 Dolibarr REST API。"""

import argparse
import json
import os
import urllib.error
import urllib.request


def build_request(api_url: str, token: str, payload: dict | None = None):
    """构造带 DOLAPIKEY 的请求；token 从环境变量读取，不硬编码。"""
    data = None
    headers = {
        "DOLAPIKEY": token,
        "Content-Type": "application/json",
        "Accept": "application/json",
    }
    if payload is not None:
        data = json.dumps(payload).encode("utf-8")
    return urllib.request.Request(api_url, data=data, headers=headers, method="POST" if data else "GET")


def request_json(api_url: str, token: str, payload: dict | None = None):
    """显式处理非 2xx、超时和 JSON 解析失败，不静默吞掉错误。"""
    try:
        with urllib.request.urlopen(build_request(api_url, token, payload), timeout=10) as response:
            status = response.status
            body = response.read().decode("utf-8", errors="replace")
    except urllib.error.HTTPError as error:
        status = error.code
        body = error.read().decode("utf-8", errors="replace")
    except urllib.error.URLError as error:
        print(f"NETWORK_ERROR: {error.reason}")
        return None, None

    print(f"HTTP {status}")
    if not (200 <= status < 300):
        print(f"API_ERROR: {body[:500]}")
        return status, None

    try:
        return status, json.loads(body) if body else None
    except json.JSONDecodeError as error:
        print(f"JSON_PARSE_ERROR: {error}; raw={body[:500]}")
        return status, None


def print_products(products):
    """打印产品列表；Dolibarr 不同版本字段名可能不同，这里做兼容读取。"""
    if not isinstance(products, list):
        print("EMPTY_OR_INVALID_PRODUCT_LIST")
        return
    for product in products:
        ref = product.get("ref", "")
        label = product.get("label", "")
        rowid = product.get("id", product.get("rowid", ""))
        print(f"PRODUCT id={rowid} ref={ref} label={label}")


def find_product(products, reference: str):
    if not isinstance(products, list):
        return None
    for product in products:
        if product.get("ref") == reference:
            return product
    return None


def main() -> None:
    parser = argparse.ArgumentParser(description="Dolibarr WMS 桌面端验证")
    parser.add_argument("--api-url", default="http://localhost/api/index.php", help="API 根地址")
    parser.add_argument("--token", default=os.environ.get("DOLAPIKEY", ""), help="DOLAPIKEY，建议用环境变量传入")
    parser.add_argument("--action", choices=["products", "movement"], default="products")
    parser.add_argument("--product-ref", default="Eau")
    parser.add_argument("--warehouse-id", type=int, default=1)
    parser.add_argument("--qty", type=int, default=1)
    args = parser.parse_args()

    if not args.token:
        parser.error("请通过 --token 或环境变量 DOLAPIKEY 提供 API token")

    status, products = request_json(f"{args.api_url}/products", args.token)
    if products is None:
        return
    print_products(products)

    if args.action != "movement":
        return

    product = find_product(products, args.product_ref)
    if product is None:
        print(f"PRODUCT_UNKNOWN: {args.product_ref}")
        return

    product_id = product.get("id", product.get("rowid"))
    if product_id is None:
        print("PRODUCT_ID_MISSING")
        return

    # 字段名需以 API Explorer 为准；这里给出教学环境常见写法。
    payload = {
        "product_id": product_id,
        "warehouse_id": args.warehouse_id,
        "qty": args.qty,
        "movementtype": 1,
        "label": f"bootstrap-{args.product_ref}",
    }
    status, result = request_json(f"{args.api_url}/stockmovements", args.token, payload)
    if status is not None and 200 <= status < 300:
        print("STOCK_MOVEMENT_OK")


if __name__ == "__main__":
    main()
