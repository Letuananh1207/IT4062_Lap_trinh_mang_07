const BRIDGE_URL = "http://localhost:3001/api/send";

export async function sendCommand(command) {
  const r = await fetch(BRIDGE_URL, {
    method: "POST",
    headers: { "Content-Type": "application/json" },
    body: JSON.stringify({ command }),
  });
  const data = await r.json();
  if (!r.ok) throw new Error(data?.error || "Request failed");
  return data; // {code, message, data}
}

// tránh ký tự '|' làm vỡ format command
export function safeField(s) {
  return String(s ?? "").replaceAll("|", " ").trim();
}
