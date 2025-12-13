import { createContext, useContext, useMemo, useState } from "react";

const AuthCtx = createContext(null);

const EMPTY = { userId: "", username: "", level: "A", role: "student" };

export function AuthProvider({ children }) {
  const [auth, setAuthState] = useState(() => {
    const raw = localStorage.getItem("auth");
    return raw ? JSON.parse(raw) : EMPTY;
  });

  const api = useMemo(() => ({
    auth,
    setAuth: (next) => {
      setAuthState(next);
      localStorage.setItem("auth", JSON.stringify(next));
    },
    logout: () => {
      setAuthState(EMPTY);
      localStorage.setItem("auth", JSON.stringify(EMPTY));
    }
  }), [auth]);

  return <AuthCtx.Provider value={api}>{children}</AuthCtx.Provider>;
}

export function useAuth() {
  return useContext(AuthCtx);
}
