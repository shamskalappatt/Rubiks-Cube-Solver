import "./App.css";

import { Canvas } from "@react-three/fiber";
import { OrbitControls } from "@react-three/drei";
import { useState, useRef } from "react";
import Cube from "./components/Cube";
import COLORS from "./data/colors";



function App() {
    const [loading, setLoading] = useState(false);
    const [solution, setSolution] = useState([]);
    const [selectedColor, setSelectedColor] = useState(COLORS.U);
    const cubeRef = useRef(null);
    async function solve() {
        setLoading(true);

        try {
            const cubeState = cubeRef.current.createState();

            const response = await fetch("http://localhost:8080/solve", {
                method: "POST",
                headers: {
                    "Content-Type": "application/json",
                },
                body: JSON.stringify({
                    cube: cubeState,
                }),
            });

            const data = await response.json();

            console.log(data.solution);
            setSolution(data.solution);
        } catch (err) {
            console.error(err);
        } finally {
            setLoading(false);
        }
    }

  return (
    <div className="app">
      <h1>Rubik's Cube Solver</h1>

      <div className="cube-container">
        <Canvas camera={{ position: [4, 4, 4] }}>
          <ambientLight intensity={2} />

          <directionalLight position={[5, 5, 5]} />

          <Cube
          ref = {cubeRef}
          selectedColor = {selectedColor}
          />

          <OrbitControls
              rotateSpeed={0.5}
              zoomSpeed={0.7}
              panSpeed={0.6}
          />
        </Canvas>
        <p>Front = Green</p><p>Up = White</p>
      </div>
      <div className="paletteContainer">
        <h2>Color Palette:</h2>
        <div className="palette">
          <button
            className={selectedColor == COLORS.U ? "selected" : ""}
            style = {{background:COLORS.U}}
            onClick = {() => setSelectedColor(COLORS.U)}>
          </button>
          <button
            className={selectedColor == COLORS.R ? "selected" : ""}
            style = {{background:COLORS.R}}
            onClick = {() => setSelectedColor(COLORS.R)}>
          </button>
          <button 
            className={selectedColor == COLORS.F ? "selected" : ""}
            style = {{background:COLORS.F}}
            onClick = {() => setSelectedColor(COLORS.F)}>
          </button>
          <button 
            className={selectedColor == COLORS.D ? "selected" : ""}
            style = {{background:COLORS.D}}
            onClick = {() => setSelectedColor(COLORS.D)}>
          </button>
          <button 
            className={selectedColor == COLORS.L ? "selected" : ""}
            style = {{background:COLORS.L}}
            onClick = {() => setSelectedColor(COLORS.L)}>
          </button>
          <button 
            className={selectedColor == COLORS.B ? "selected" : ""}
            style = {{background:COLORS.B}}
            onClick = {() => setSelectedColor(COLORS.B)}>
          </button>
        </div>
      </div>
      <div className="buttons">
        <button onClick={solve}>Solve</button>
      </div>

      <div className="output">
          <h2>Solution</h2>
          {
            loading ? (
               <div className="spinner"></div>
            ) : ( 
              <p>{solution.join(" ")}</p>
            )
          }
      </div>
    </div>
  );
}

export default App;