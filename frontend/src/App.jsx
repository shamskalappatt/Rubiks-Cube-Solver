import "./App.css";

import { Canvas } from "@react-three/fiber";
import { OrbitControls } from "@react-three/drei";
import { useState, useRef } from "react";
import Cube from "./components/Cube";
import COLORS from "./data/colors";



function App() {
    const [solution, setSolution] = useState([]);
    const [selectedColor, setSelectedColor] = useState(COLORS.U);
    const cubeRef = useRef(null);
    async function solve()
    {
        const cubeState = cubeRef.current.createState();

        const response = await fetch("http://localhost:8080/solve", {
            method: "POST",

            headers: {
                "Content-Type": "application/json"
            },

            body: JSON.stringify({
                cube: cubeState
            })
        });

        const data = await response.json();

        console.log(data.solution);
        setSolution(data.solution);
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
      </div>

      <div className="palette">
        <button 
          style = {{background:COLORS.U}}
          onClick = {() => setSelectedColor(COLORS.U)}>
        </button>
        <button 
          style = {{background:COLORS.R}}
          onClick = {() => setSelectedColor(COLORS.R)}>
        </button>
        <button 
          style = {{background:COLORS.F}}
          onClick = {() => setSelectedColor(COLORS.F)}>
        </button>
        <button 
          style = {{background:COLORS.D}}
          onClick = {() => setSelectedColor(COLORS.D)}>
        </button>
        <button 
          style = {{background:COLORS.L}}
          onClick = {() => setSelectedColor(COLORS.L)}>
        </button>
        <button 
          style = {{background:COLORS.B}}
          onClick = {() => setSelectedColor(COLORS.B)}>
        </button>
      </div>

      <div className="buttons">
        <button onClick={solve}>Solve</button>
      </div>

      <div className="output">
          <h2>Solution</h2>
          <p>{solution.join(" ")}</p>
      </div>
    </div>
  );
}

export default App;