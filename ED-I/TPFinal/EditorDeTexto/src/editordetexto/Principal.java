/*
 * Click nbfs://nbhost/SystemFileSystem/Templates/Licenses/license-default.txt to change this license
 * Click nbfs://nbhost/SystemFileSystem/Templates/Classes/Class.java to edit this template
 */
package editordetexto;

import java.awt.BorderLayout;
import java.awt.Color;
import java.awt.Image;
import java.awt.event.ActionEvent;
import java.awt.event.ActionListener;
import java.awt.event.MouseAdapter;
import java.awt.event.MouseEvent;
import java.awt.event.MouseListener;
import java.io.BufferedReader;
import java.io.File;
import java.io.FileNotFoundException;
import java.io.FileReader;
import java.io.FileWriter;
import java.io.IOException;
import java.net.URL;
import java.util.ArrayList;
import java.util.logging.Level;
import java.util.logging.Logger;
import javax.swing.*;
import javax.swing.event.ChangeEvent;
import javax.swing.event.ChangeListener;
import javax.swing.text.DefaultEditorKit;
import javax.swing.undo.UndoManager;

/**
 *
 * @author Lucas
 */
public class Principal {
    
    public static void main(String[] args) {
        Moldura moldura = new Moldura();
        moldura.setDefaultCloseOperation(JFrame.EXIT_ON_CLOSE);
        moldura.setVisible(true);
        
    }
}

class Moldura extends JFrame {
    
    public Moldura() {
        setBounds(300, 300, 600, 600);
        setTitle("Editor de Texto");
        add(new Painel(this));
    }
}

class Painel extends JPanel {
    
    public Painel(JFrame moldura) {
        
        setLayout(new BorderLayout());

        //Menu
        JPanel painelMenu = new JPanel();
        items = new JMenuItem[8];
        
        painelMenu.setLayout(new BorderLayout());
        
        menu = new JMenuBar();
        arquivo = new JMenu("Arquivo");
        editar = new JMenu("Editar");
        ver = new JMenu("Ver");
        selecao = new JMenu("Seleção");
        aparencia = new JMenu("Aparência");
        
        menu.add(arquivo);
        menu.add(editar);
        menu.add(ver);
        menu.add(selecao);
        menu.add(aparencia);

        //Menu Arquivo
        criarItem("Novo Arquivo", "arquivo", "novo");
        criarItem("Abrir arquivo", "arquivo", "abrir");
        arquivo.addSeparator();
        criarItem("Salvar", "arquivo", "salvar");
        criarItem("Salvar como", "arquivo", "salvarComo");

        //Menu Editar
        criarItem("Desfazer", "editar", "desfazer");
        criarItem("Refazer", "editar", "refazer");
        editar.addSeparator();
        criarItem("Cortar", "editar", "cortar");
        criarItem("Copiar", "editar", "copiar");
        criarItem("Colar", "editar", "colar");

        //Menu Ver
        criarItem("Numeração", "ver", "numeracao");
        ver.add(aparencia);
        criarItem("Tema Normal", "aparencia", "normal");
        criarItem("Tema Escuro", "aparencia", "dark");

        //Menu Seleção
        criarItem("Selecionar Tudo", "selecao", "");
        
        painelMenu.add(menu, BorderLayout.NORTH);

        //Área de texto
        tPane = new JTabbedPane();
        
        listaFile = new ArrayList<File>();
        listaAreaTexto = new ArrayList<JTextPane>();
        listaScroll = new ArrayList<JScrollPane>();
        listaManager = new ArrayList<UndoManager>();
        
        Utilidades.desativaItem(items);

        //Barra de ferramentas
        ferramentas = new JToolBar(JToolBar.VERTICAL);
        url = Principal.class.getResource("/imagens/marca-x.png");
        Utilidades.addButton(url, ferramentas, "Fechar").addActionListener(new ActionListener() {
            @Override
            public void actionPerformed(ActionEvent e) {
                int selecao = tPane.getSelectedIndex();
                if (selecao != -1) {
                    listaScroll.get(tPane.getSelectedIndex()).setRowHeader(null);
                    tPane.remove(selecao);
                    listaScroll.remove(selecao);
                    listaManager.remove(selecao);
                    listaFile.remove(selecao);
                    
                    contadorPainel--;
                    
                    if (tPane.getSelectedIndex() == -1) {
                        existePainel = false;
                    }
                }
            }
        });
        
        url = Principal.class.getResource("/imagens/mais.png");
        Utilidades.addButton(url, ferramentas, "Novo").addActionListener(new ActionListener() {
            @Override
            public void actionPerformed(ActionEvent e) {
                criarPainel();
                if (existePainel) Utilidades.ativaItems(items);
            }
        });

        //Painel extra
        painelExtra = new JPanel();
        painelExtra.setLayout(new BorderLayout());
        
        JPanel painelEsquerdo = new JPanel();
        labelAlfinete = new JLabel();
        url = Principal.class.getResource("/imagens/alfinete.png");
        labelAlfinete.setIcon(new ImageIcon(new ImageIcon(url).getImage().getScaledInstance(20, 20, Image.SCALE_SMOOTH)));
        labelAlfinete.addMouseListener(new MouseAdapter() {
            public void mouseEntered(MouseEvent e) {
                url = Principal.class.getResource("/imagens/alfineteSelecao.png");
                labelAlfinete.setIcon(new ImageIcon(new ImageIcon(url).getImage().getScaledInstance(20, 20, Image.SCALE_SMOOTH)));
            }
            
            public void mouseExited(MouseEvent e) {
                if (estadoAlfinete) {
                    url = Principal.class.getResource("/imagens/alfineteSelecao.png");
                    labelAlfinete.setIcon(new ImageIcon(new ImageIcon(url).getImage().getScaledInstance(20, 20, Image.SCALE_SMOOTH)));                    
                } else {
                    url = Principal.class.getResource("/imagens/alfinete.png");
                    labelAlfinete.setIcon(new ImageIcon(new ImageIcon(url).getImage().getScaledInstance(20, 20, Image.SCALE_SMOOTH)));
                }                
            }
            
            public void mousePressed(MouseEvent e) {
                estadoAlfinete = !estadoAlfinete;
                moldura.setAlwaysOnTop(estadoAlfinete);
            }
        });
        
        painelEsquerdo.add(labelAlfinete);
        
        JPanel painelCentro = new JPanel();
        slider = new JSlider(8, 38, 14);
        slider.setMajorTickSpacing(6);
        slider.setMinorTickSpacing(2);
        //slider.setPaintTicks(true);
        slider.setPaintLabels(true);
        
        slider.addChangeListener(new ChangeListener() {
            @Override
            public void stateChanged(ChangeEvent e) {
                Utilidades.tamTexto(slider.getValue(), contadorPainel, listaAreaTexto);
            }
            
        });
        
        painelCentro.add(slider);
        
        painelExtra.add(painelEsquerdo, BorderLayout.WEST);
        painelExtra.add(painelCentro, BorderLayout.CENTER);

        //Menu Emergente
        menuEmergente = new JPopupMenu();
        
        JMenuItem cortar = new JMenuItem("Cortar");
        JMenuItem copiar = new JMenuItem("Copiar");
        JMenuItem colar = new JMenuItem("Colar");
        
        cortar.addActionListener(new DefaultEditorKit.CutAction());
        copiar.addActionListener(new DefaultEditorKit.CopyAction());
        colar.addActionListener(new DefaultEditorKit.PasteAction());
        
        menuEmergente.add(cortar);
        menuEmergente.add(copiar);
        menuEmergente.add(colar);

        //
        painelExtra.setComponentPopupMenu(menuEmergente);
        
        add(painelMenu, BorderLayout.NORTH);
        add(tPane, BorderLayout.CENTER);
        add(ferramentas, BorderLayout.WEST);
        add(painelExtra, BorderLayout.SOUTH);
        
    }
    
    public void criarItem(String etiqueta, String menu, String acao) {
        elementoItem = new JMenuItem(etiqueta);
        
        if (menu.equals("arquivo")) {
            arquivo.add(elementoItem);
            if (acao.equals("novo")) {
                elementoItem.addActionListener(new ActionListener() {
                    @Override
                    public void actionPerformed(ActionEvent e) {
                        criarPainel();
                    }
                });
            } else if (acao.equals("abrir")) {
                elementoItem.addActionListener(new ActionListener() {
                    @Override
                    public void actionPerformed(ActionEvent e) {
                        criarPainel();
                        JFileChooser seletorArquivos = new JFileChooser();
                        seletorArquivos.setFileSelectionMode(JFileChooser.FILES_AND_DIRECTORIES);
                        int resultado = seletorArquivos.showOpenDialog(listaAreaTexto.get(tPane.getSelectedIndex()));
                        
                        if (resultado == JFileChooser.APPROVE_OPTION) {
                            if(existePainel) Utilidades.ativaItems(items);
                            try {
                                boolean existePath = false;
                                for (int i = 0; i < tPane.getTabCount(); i++) {
                                    File f = seletorArquivos.getSelectedFile();
                                    if (listaFile.get(i).getPath().equals(f.getPath())) {
                                        existePath = true;
                                    }
                                }
                                
                                if (!existePath) {
                                    File arquivo = seletorArquivos.getSelectedFile();
                                    listaFile.set(tPane.getSelectedIndex(), arquivo);
                                    
                                    FileReader entrada = new FileReader(listaFile.get(tPane.getSelectedIndex()).getPath());
                                    
                                    BufferedReader miBuffer = new BufferedReader(entrada);
                                    String linha = "";
                                    
                                    String titulo = listaFile.get(tPane.getSelectedIndex()).getName();
                                    tPane.setTitleAt(tPane.getSelectedIndex(), titulo);
                                    
                                    while (linha != null) {
                                        linha = miBuffer.readLine();
                                        
                                        if (linha != null) {
                                            Utilidades.append(linha + "\n", listaAreaTexto.get(tPane.getSelectedIndex()));
                                        }
                                    }
                                    Utilidades.aFundo(contadorPainel, tipoFundo, slider.getValue(), listaAreaTexto);
                                } else {
                                    for (int i = 0; i < tPane.getTabCount(); i++) {
                                        File f = seletorArquivos.getSelectedFile();
                                        if (listaFile.get(i).getPath().equals(f.getPath())) {
                                            tPane.setSelectedIndex(i);
                                            
                                            listaAreaTexto.remove(tPane.getTabCount() - 1);
                                            listaScroll.remove(tPane.getTabCount() - 1);
                                            listaFile.remove(tPane.getTabCount() - 1);
                                            tPane.remove(tPane.getTabCount() - 1);
                                            contadorPainel--;
                                            break;
                                        }
                                    }
                                }
                            } catch (IOException el) {
                                el.printStackTrace();
                            }
                        } else {
                            int selecao = tPane.getSelectedIndex();
                            if (selecao != -1) {
                                listaAreaTexto.remove(tPane.getTabCount() - 1);
                                listaScroll.remove(tPane.getTabCount() - 1);
                                listaFile.remove(tPane.getTabCount() - 1);
                                tPane.remove(tPane.getTabCount() - 1);
                                contadorPainel--;
                            }
                        }
                    }
                });
            } else if (acao.equals("salvar")) {
                items[0] = elementoItem;
                elementoItem.addActionListener(new ActionListener() {
                    @Override
                    public void actionPerformed(ActionEvent e) {
                        if (listaFile.get(tPane.getSelectedIndex()).getPath().equals("")) {
                            JFileChooser salvarArquivos = new JFileChooser();
                            int opc = salvarArquivos.showSaveDialog(null);
                            
                            if (opc == JFileChooser.APPROVE_OPTION) {
                                File arquivo = salvarArquivos.getSelectedFile();
                                listaFile.set(tPane.getSelectedIndex(), arquivo);
                                tPane.setTitleAt(tPane.getSelectedIndex(), arquivo.getName());
                                
                                try {
                                    FileWriter fw = new FileWriter(listaFile.get(tPane.getSelectedIndex()).getPath());
                                    String texto = listaAreaTexto.get(tPane.getSelectedIndex()).getText();
                                    
                                    for (int i = 0; i < texto.length(); i++) {
                                        fw.write(texto.charAt(i));
                                    }
                                    
                                    fw.close();
                                    
                                } catch (IOException el) {
                                    el.printStackTrace();
                                }
                            }
                        }
                    }
                });
            } else if (acao.equals("salvarComo")) {
                items[1] = elementoItem;
                elementoItem.addActionListener(new ActionListener() {
                    @Override
                    public void actionPerformed(ActionEvent e) {
                        JFileChooser salvarArquivos = new JFileChooser();
                        int opc = salvarArquivos.showSaveDialog(null);
                        
                        if (opc == JFileChooser.APPROVE_OPTION) {
                            File arquivo = salvarArquivos.getSelectedFile();
                            listaFile.set(tPane.getSelectedIndex(), arquivo);
                            tPane.setTitleAt(tPane.getSelectedIndex(), arquivo.getName());
                            
                            try {
                                FileWriter fw = new FileWriter(listaFile.get(tPane.getSelectedIndex()).getPath());
                                String texto = listaAreaTexto.get(tPane.getSelectedIndex()).getText();
                                
                                for (int i = 0; i < texto.length(); i++) {
                                    fw.write(texto.charAt(i));
                                }
                                
                                fw.close();
                                
                            } catch (IOException el) {
                                el.printStackTrace();
                            }
                        }
                    }
                    
                });
            }
        } else if (menu.equals("editar")) {
            editar.add(elementoItem);
            if (acao.equals("desfazer")) {
                items[2] = elementoItem;
                elementoItem.addActionListener(new ActionListener() {
                    @Override
                    public void actionPerformed(ActionEvent e) {
                        if (listaManager.get(tPane.getSelectedIndex()).canUndo()) {
                            listaManager.get(tPane.getSelectedIndex()).undo();
                        }
                    }
                    
                });
            } else if (acao.equals("refazer")) {
                items[3] = elementoItem;
                elementoItem.addActionListener(new ActionListener() {
                    @Override
                    public void actionPerformed(ActionEvent e) {
                        if (listaManager.get(tPane.getSelectedIndex()).canRedo()) {
                            listaManager.get(tPane.getSelectedIndex()).redo();
                        }
                    }
                    
                });
            } else if (acao.equals("cortar")) {
                items[4] = elementoItem;
                elementoItem.addActionListener(new DefaultEditorKit.CutAction());
            } else if (acao.equals("copiar")) {
                items[5] = elementoItem;
                elementoItem.addActionListener(new DefaultEditorKit.CopyAction());
            } else if (acao.equals("colar")) {
                items[6] = elementoItem;
                elementoItem.addActionListener(new DefaultEditorKit.PasteAction());
            }
        } else if (menu.equals("ver")) {
            ver.add(elementoItem);
            if (acao.equals("numeracao")) {
                elementoItem.addActionListener(new ActionListener() {
                    @Override
                    public void actionPerformed(ActionEvent e) {
                        numeracao = !numeracao;
                        
                        Utilidades.viewNumeracao(contadorPainel, numeracao, listaAreaTexto, listaScroll);
                    }
                    
                });
            }
        } else if (menu.equals("selecao")) {
            selecao.add(elementoItem);
            items[7] = elementoItem;
            elementoItem.addActionListener(new ActionListener() {
                @Override
                public void actionPerformed(ActionEvent e) {
                    listaAreaTexto.get(tPane.getSelectedIndex()).selectAll();
                }
                
            });
        } else if (menu.equals("aparencia")) {
            aparencia.add(elementoItem);
            
            if (acao.equals("normal")) {
                elementoItem.addActionListener(new ActionListener() {
                    @Override
                    public void actionPerformed(ActionEvent e) {
                        tipoFundo = "w";
                        
                        if (tPane.getTabCount() > 0) {
                            Utilidades.aFundo(contadorPainel, tipoFundo, slider.getValue(), listaAreaTexto);
                        }
                        
                    }                    
                });
            } else if (acao.equals("dark")) {
                elementoItem.addActionListener(new ActionListener() {
                    @Override
                    public void actionPerformed(ActionEvent e) {
                        tipoFundo = "d";
                        
                        if (tPane.getTabCount() > 0) {
                            Utilidades.aFundo(contadorPainel, tipoFundo, slider.getValue(), listaAreaTexto);
                        }
                        
                    }                    
                });
            }
        }
    }
    
    public void criarPainel() {
        janela = new JPanel();
        janela.setLayout(new BorderLayout());
        
        listaFile.add(new File(""));
        listaAreaTexto.add(new JTextPane());
        listaScroll.add(new JScrollPane(listaAreaTexto.get(contadorPainel)));
        listaManager.add(new UndoManager());
        
        listaAreaTexto.get(contadorPainel).getDocument().addUndoableEditListener(listaManager.get(contadorPainel));
        
        listaAreaTexto.get(contadorPainel).setComponentPopupMenu(menuEmergente);
        
        janela.add(listaScroll.get(contadorPainel), BorderLayout.CENTER);
        
        tPane.addTab("Título", janela);
        
        Utilidades.viewNumeracaoInicio(numeracao, listaAreaTexto.get(contadorPainel), listaScroll.get(contadorPainel));
        tPane.setSelectedIndex(contadorPainel);
        contadorPainel++;
        Utilidades.aFundo(contadorPainel, tipoFundo, slider.getValue(), listaAreaTexto);
        existePainel = true;
    }
    
    private String tipoFundo = "w";
    private boolean numeracao = false;
    private int contadorPainel = 0;
    private boolean existePainel = false;
    
    private JTabbedPane tPane;
    private JPanel janela;
    private JPanel painelExtra;
    
    private ArrayList<JTextPane> listaAreaTexto;
    private ArrayList<JScrollPane> listaScroll;
    private ArrayList<UndoManager> listaManager;
    private ArrayList<File> listaFile;
    private JMenuBar menu;
    private JMenu arquivo, editar, selecao, ver, aparencia;
    private JMenuItem elementoItem;
    private JToolBar ferramentas;
    private URL url;
    
    private boolean estadoAlfinete = false;
    private JLabel labelAlfinete;
    private JSlider slider;
    
    private JPopupMenu menuEmergente;
    private JMenuItem items[];
}
